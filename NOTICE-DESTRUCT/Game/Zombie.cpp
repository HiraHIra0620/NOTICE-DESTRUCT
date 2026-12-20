#include "stdafx.h"
#include "Zombie.h"
#include "Player.h"
#include "SEManager.h"
#include "Game.h"
/// 
/// 敵1の設定
///
namespace
{
	int   ENEMY_HP      = 3;        // 体力

	float MOVE_SPEED    = 770.0;    // 追跡時の移動速度
	float WANDER_SPEED  = 520.0f;   // 徘徊時の移動速度
	float SIGHT_TIME    = 25.0f;     // 見失ってからの追跡時間
	float VIEW_DISTANCE = 4500.0f;  // 視認距離
	float FIELD_VIEW    = 130.0f;   // 視野角
	float EYE_HIGHT     = 100.0f;   // 目の高さ

	// 徘徊設定
	float WANDER_RADIUS_MIN = 200.0f;
	float WANDER_RADIUS_MAX = 900.0f;
	float WANDER_WAIT_MIN   = 1.5f;
	float WANDER_WAIT_MAX   = 3.5f;
	float WANDER_ARRIVE_DIST = 80.0f;
};

bool Zombie::OnStart()
{
	// 体力設定
	m_hp = ENEMY_HP;
	
	// 視界設定
	SetVision(
		VIEW_DISTANCE, 
		FIELD_VIEW,
		EYE_HIGHT);

	// 視界をON
	SetUseVision(true);

	// 何秒かの間追跡を続ける
	SetLostSightTime(SIGHT_TIME);

	m_seManager = FindGO<SEManager>("seManager");
	m_player = FindGO<Player>("player");
	m_breathSE = m_seManager ? m_seManager->PlayLoopSE(0, m_position,3000.0f) : nullptr;

	// 徘徊の基準位置
	m_spawnPosition = m_position;
	m_hasWanderTarget = false;
	m_wanderWaitTimer = 0.5f; // 開始直後に少し待ってから徘徊開始
	m_wanderRepathTimer = 0.0f;

	if (!m_rngInitialized)
	{
		std::random_device rd;
		m_rng.seed(rd());
		m_rngInitialized = true;
	}

	return true;
}

bool Zombie::TryPickNewWanderTarget()
{
	if (m_naviMesh == nullptr) {
		return false;
	}

	std::uniform_real_distribution<float> angleDist(0.0f, 6.28318530718f);
	std::uniform_real_distribution<float> radiusDist(WANDER_RADIUS_MIN, WANDER_RADIUS_MAX);

	// ランダムな目標候補をいくつか試して、経路が作れる点を採用する
	for (int i = 0; i < 8; i++)
	{
		const float angle = angleDist(m_rng);
		const float radius = radiusDist(m_rng);
		Vector3 candidate = m_spawnPosition;
		candidate.x += cosf(angle) * radius;
		candidate.z += sinf(angle) * radius;
		candidate.y = m_position.y;

		// 近すぎる候補は捨てる
		Vector3 diff = candidate - m_position;
		diff.y = 0.0f;
		if (diff.Length() < 150.0f) {
			continue;
		}

		if (UpdatePathToTarget(candidate, true, 99999.0f, 0.0f))
		{
			m_wanderTarget = candidate;
			m_hasWanderTarget = true;
			m_wanderRepathTimer = 0.5f;
			return true;
		}
	}

	return false;
}

void Zombie::UpdateWander()
{
	// 到達→待機→再抽選→移動
	if (!m_hasWanderTarget)
	{
		m_wanderWaitTimer -= g_gameTime->GetFrameDeltaTime();
		if (m_wanderWaitTimer > 0.0f)
		{
			// 待機中
			if (m_footstepSE != nullptr && m_seManager != nullptr)
			{
				m_seManager->StopLoopSE(m_footstepSE);
				m_footstepSE = nullptr;
			}
			return;
		}

		if (TryPickNewWanderTarget() == false)
		{
			// 失敗したら少し待って再試行
			m_wanderWaitTimer = 1.0f;
			return;
		}
	}

	// 目標までの距離判定
	Vector3 toTarget = m_wanderTarget - m_position;
	toTarget.y = 0.0f;
	if (toTarget.Length() <= WANDER_ARRIVE_DIST)
	{
		m_hasWanderTarget = false;
		ClearPath();

		std::uniform_real_distribution<float> waitDist(WANDER_WAIT_MIN, WANDER_WAIT_MAX);
		m_wanderWaitTimer = waitDist(m_rng);

		if (m_footstepSE != nullptr && m_seManager != nullptr)
		{
			m_seManager->StopLoopSE(m_footstepSE);
			m_footstepSE = nullptr;
		}
		return;
	}

	// 経路の再探索は間引く（柱が多いステージ向けに負荷抑制）
	m_wanderRepathTimer -= g_gameTime->GetFrameDeltaTime();
	if (m_wanderRepathTimer <= 0.0f)
	{
		m_wanderRepathTimer = 0.75f;
		UpdatePathToTarget(m_wanderTarget, false, 99999.0f, 0.75f);
	}

	MoveAlongPath(WANDER_SPEED);

	// 徘徊中の足音
	if (m_seManager != nullptr)
	{
		if (m_isPathCreated)
		{
			if (m_footstepSE == nullptr)
			{
				m_footstepSE = m_seManager->PlayLoopSE(10, m_position,4000.0f);
			}
			else
			{
				m_seManager->UpdateLoopSEPosition(m_footstepSE, m_position);
			}
		}
		else
		{
			// 経路が切れたら再抽選待ちにする
			m_hasWanderTarget = false;
			m_wanderWaitTimer = 0.5f;
			if (m_footstepSE != nullptr)
			{
				m_seManager->StopLoopSE(m_footstepSE);
				m_footstepSE = nullptr;
			}
		}
	}
}

void Zombie::Update()
{
	if (m_isDead)
	{
		m_modelRender.PlayAnimation(enAnimationClip_Dying, 0.2f);
	}
	else if (!m_isChasing)
	{
		// 徘徊中もRunアニメを使う（移動していない待機時はidle）
		if (m_hasWanderTarget && m_isPathCreated)
		{
			m_modelRender.PlayAnimation(enAnimationClip_Run, 0.2f);
		}
		else
		{
			m_modelRender.PlayAnimation(enAnimationClip_idle, 0.2f);
		}
	}
	else
	{
		m_modelRender.PlayAnimation(enAnimationClip_Run, 0.2f);
	}

	// モデル更新・位置反映は毎フレーム行う(死亡アニメ再生のため)
	UpdateCommon();
	
	if (m_breathSE != nullptr && m_seManager != nullptr)
	{
		m_seManager->UpdateLoopSEPosition(m_breathSE, m_position);
	}

	if (m_isDead)
	{
		if (m_breathSE != nullptr && m_seManager != nullptr)
		{
			m_seManager->StopLoopSE(m_breathSE);
			m_breathSE = nullptr;
		}
		if (m_footstepSE != nullptr && m_seManager != nullptr)
		{
			m_seManager->StopLoopSE(m_footstepSE);
			m_footstepSE = nullptr;
		}

		// 死亡アニメが終わり、画面外に出たら削除
		if (!m_modelRender.IsPlayingAnimation() && !IsInScreen())
		{
			Game* game = FindGO<Game>("game");
			if (game != nullptr) { game->RemoveEnemy(this); }
			m_physicsGhostObject.Release();
			DeleteGO(this);
		}
		return;
	}

	if (m_isJumscareStarted) return;

	// プレイヤーが視認できるか確認（毎フレームのRayTestを避けるため間引く）
	m_player = FindGO<Player>("player");
	const float dt = g_gameTime->GetFrameDeltaTime();
	m_visionCheckTimer -= dt;
	if (m_visionCheckTimer <= 0.0f)
	{
		m_visionCheckTimer = 0.1f; // 0.1秒ごとに視認判定
		m_canSeePlayer = CanSeePlayer();
	}

	// 追跡管理
	UpdateChase();
	

	///
	/// ゾンビ特有の更新処理
	///


	// 追跡していないなら徘徊
	if (!m_isChasing)
	{
		UpdateWander();
		return;
	}
		
	if (m_player == nullptr)
	{
		return;
	}

	// 追跡開始時は徘徊状態をリセット
	m_hasWanderTarget = false;
	m_wanderWaitTimer = 0.0f;

	// 経路を更新（内部で再探索頻度を間引く）
	UpdatePath();

	// 経路に沿って移動
	MoveAlongPath(MOVE_SPEED);


	// 足音の再生・停止
	if (m_seManager != nullptr)
	{
		if (m_isPathCreated)
		{
			if (m_footstepSE == nullptr)
			{
				m_footstepSE = m_seManager->PlayLoopSE(10, m_position);
			}
			else
			{
				m_seManager->UpdateLoopSEPosition(m_footstepSE, m_position);
			}
		}
		else
		{
			if (m_footstepSE != nullptr)
			{
				m_seManager->StopLoopSE(m_footstepSE);
				m_footstepSE = nullptr;
			}
		}
	}
}


void Zombie::OnDead()
{
	// 即削除せず、死亡アニメ再生完了 + 画面外で削除する
	m_isDeathAnimationFinished = false;
}