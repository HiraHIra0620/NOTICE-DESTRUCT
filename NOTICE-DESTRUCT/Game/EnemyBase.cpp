#include "stdafx.h"
#include "EnemyBase.h"
#include "Game.h"
#include "Player.h"
#include "MainCamera.h"
#include "SEManager.h"
#include <cmath>

bool EnemyBase::Start()
{

	//待機アニメーションクリップのロード。
	m_animClips[enAnimationClip_idle].Load(GetAnimationFilePath(enAnimationClip_idle));
	
	//ループフラグを設定する。
	m_animClips[enAnimationClip_idle].SetLoopFlag(true);

	//走るアニメーションクリップのロード。
	m_animClips[enAnimationClip_Run].Load(GetAnimationFilePath(enAnimationClip_Run));
	
	//ループフラグを設定する。
	m_animClips[enAnimationClip_Run].SetLoopFlag(true);

	//死亡アニメーションクリップのロード。
	m_animClips[enAnimationClip_Dying].Load(GetAnimationFilePath(enAnimationClip_Dying));

	//ループフラグを設定する。
	m_animClips[enAnimationClip_Dying].SetLoopFlag(false);

	m_modelRender.Init(GetModelFilePath(),GetAnimationClip(), *GetEnAnimation(), enModelUpAxisZ);
	m_physicsGhostObject.CreateBox(m_position, m_rotation, Vector3(130.0f, 450.0f, 130.0f));

	m_modelRender.SetShadowCasterFlag(false);
	m_modelRender.SetPosition(m_position);
	m_modelRender.SetRotation(m_rotation);
	m_modelRender.SetScale(m_scale);
	m_modelRender.Update();


	auto& collision =
		m_physicsGhostObject.GetbtCollisionObject();

	collision.setUserIndex(1);
	collision.setUserPointer(this);
	
	
	// 当たり判定を可視化
	//PhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();

	// エネミーごとの初期化
	if (!OnStart())
	{
		return false;
	}

	return true;
}

void EnemyBase::Update()
{
	UpdateCommon();
}


void EnemyBase::UpdateCommon()
{
	// 死亡後は当たり判定/ジャンプスケアを止め、モデル更新のみ行う
	if (m_isDead)
	{
		m_modelRender.SetScale(m_scale);
		 m_modelRender.SetRotation(m_rotation);
		 m_modelRender.SetPosition(m_position);
		 m_modelRender.Update();
		return;
	}

	// プレイヤー参照を取得（削除済みケースに備えて毎フレーム確認）
	m_player = FindGO<Player>("player");

	if (m_player != nullptr)
	{
		Vector3 playerPos = m_player->GetPosition();
		Vector3 distance = playerPos - m_position;
		float length = distance.Length();

		// 近距離ならジャンプスケア開始
		if (length <= 100.0f)
		{
			StartJumpscare();
		}
	}

	// ヒットボックスの更新
	m_physicsGhostObject.SetPosition(m_position + Vector3(0.0f, 180.0f, 0.0f));
	m_physicsGhostObject.SetRotation(m_rotation);

	// モデル更新
	m_modelRender.SetScale(m_scale);
		 m_modelRender.SetRotation(m_rotation);
		 m_modelRender.SetPosition(m_position);
		 m_modelRender.Update();
}


void EnemyBase::TakeDamage(int damage)
{
	// 死亡していたらそのまま返る
	if (m_isDead)
	{
		return;
	}

	m_hp -= damage;

	// HPが0なら死亡処理を行う
	if (m_hp <= 0)
	{
		m_hp = 0;
		m_isDead = true;

		OnDead();
	}
}

bool EnemyBase::IsPlayerInViewRange(
	const Vector3& playerPosition)
{
	// 自分からプレイヤーへの方向
	Vector3 direction = playerPosition - m_position;

	// 高さは無視
	direction.y = 0.0f;

	// 距離を計算
	float distance = direction.Length();

	// 視認距離外
	if (distance > m_viewDistance)
	{
		return false;
	}

	// 0除算防止
	if (distance <= 0.001f)
	{
		return true;
	}

	// 正規化
	direction.Normalize();

	

	// 自身の正面方向
	Vector3 forward = Vector3::AxisZ;
	m_rotation.Apply(forward);
	forward.y = 0.0f;
	
	float forwardLemgth = forward.Length();

	if (forwardLemgth <= 0.001f)
	{
		return false;
	}

	forward.Normalize();

	// 内積で角度を判定
	float dot =
		forward.x * direction.x +
		forward.z * direction.z;

	// 視野角を半分にしてcosに変換
	const float PI = 3.14159265f;
	float halfAngle = m_viewAngle * 0.5f;
	float limit = std::cos(halfAngle * PI / 180.0f);

	return dot >= limit;
}


bool EnemyBase::CanSeePlayer()
{
	if (!m_useVision)
	{
		return false;
	}

	if (m_player == nullptr)
	{
		m_player = FindGO<Player>("player");
	}

	if (m_player == nullptr)
	{
		return false;
	}

	Vector3 playerPosition = m_player->GetPosition();

	// 距離と視野角を確認
	if (!IsPlayerInViewRange(playerPosition))
	{
		return false;
	}

	// 自身の目の位置
	Vector3 rayStart = m_position;
	rayStart.y += m_eyeHeight;

	Vector3 rayEnd = playerPosition;

	Vector3 hitPos;
	const btCollisionObject* hitObject = nullptr;

	if (!PhysicsWorld::GetInstance()->RayTest(
		rayStart,
		rayEnd,
		hitPos,
		hitObject))
	{
		
		return false;
	}
	
	if (hitObject == nullptr)
	{
		return false;
	}


	// 最初にぶつかった当たり判定がプレイヤーなら発見
	if (hitObject->getUserIndex() == 0)
	{
		return true;
	}

	//壁などなら発見してない
	return false;
}


void EnemyBase::UpdateChase() 
{
	if (m_player == nullptr)
	{
		m_player = FindGO<Player>("player");
	}

	if (m_canSeePlayer)
	{
		// プレイヤーを視認した
		m_isChasing = true;

		// 追跡期間をリセット
		m_lostSightTimer = 0.0f;

		// プレイヤーの位置を記憶
		if (m_player != nullptr)
		{
			m_lastKnowPosition = m_player->GetPosition();
		}
	}
	else if (m_isChasing)
	{
		// 見失ってから時間加算
		m_lostSightTimer += g_gameTime->GetFrameDeltaTime();

		// 一定時間を超えたら追跡終了
		if (m_lostSightTimer >= m_lostSightLimit)
		{
			m_isChasing = false;
		}
	}
}


bool EnemyBase::UpdatePathToTarget(const Vector3& target, bool forceRepath, float repathDistance, float repathInterval)
{
	// NaviMeshが設定されていない場合
	if (m_naviMesh == nullptr) return false;

	const float deltaTime = g_gameTime->GetFrameDeltaTime();
	m_pathUpdateTimer -= deltaTime;

	Vector3 difference = target - m_lastPathTargetPosition;
	difference.y = 0.0f;

	const bool targetMovedFar = difference.Length() >= repathDistance;
	const bool timerReady = m_pathUpdateTimer <= 0.0f;

	if (forceRepath || !m_isPathCreated || (timerReady && targetMovedFar))
	{
		m_pathUpdateTimer = repathInterval;

		m_pathFinding.Execute(
			m_path,
			*m_naviMesh,
			m_position,
			target,
			PhysicsWorld::GetInstance(),
			50.0f,
			200.0f
		);

		m_lastPathTargetPosition = target;
		m_isPathCreated = !m_path.IsEmpty();
	}

	return m_isPathCreated;
}

void EnemyBase::UpdatePath()
{
	// 追跡用: 最後に見たプレイヤー位置へ向かう
	UpdatePathToTarget(m_lastKnowPosition, false, 150.0f, 0.25f);
}


void EnemyBase::MoveAlongPath(float moveSpeed)
{
	if (!m_isPathCreated) return;

	bool isEnd = false;

	float deltaTime = g_gameTime->GetFrameDeltaTime();

	m_position = m_path.Move(
		m_position,
		moveSpeed * deltaTime,
		isEnd,
		PhysicsWorld::GetInstance()
	);

	// 経路の目的地に到達したら
	if (isEnd)
	{
		m_isPathCreated = false;
		return;
	}

	// 移動方向に体を向かせる
	Vector3 direction = m_lastPathTargetPosition - m_position;
	direction.y = 0.0f;

	if (direction.Length() > 0.001f)
	{
		direction.Normalize();

		Quaternion targetRotation;
		targetRotation.SetRotationYFromDirectionXZ(direction);

		// 回転を滑らかに補間
		Quaternion result;
		result.Slerp(
			3.0f * g_gameTime->GetFrameDeltaTime(),
			m_rotation,
			targetRotation
		);

		m_rotation.Set(result);
	}
}


void EnemyBase::StartJumpscare()
{
	// 繰り返し処理させない
	if (m_isJumscareStarted) return;

	m_isJumscareStarted = true;

	// ジャンプスケア開始
	MainCamera* camera = FindGO<MainCamera>("mainCamera");
	
	if (m_seManager != nullptr && m_breathSE != nullptr)
	{
		m_seManager->StopLoopSE(m_breathSE);
		m_breathSE = nullptr;
	}

	if (m_seManager == nullptr)
	{
		m_seManager = FindGO<SEManager>("seManager");
	}
	if (m_seManager != nullptr)
	{
		m_seManager->PlaySE(3, m_position,7000.0f);
		m_seManager->PlaySE(5, m_position,7000.0f);
	}
	
	if (camera != nullptr)
	{
		camera->StartJumpscareCamera(m_position,m_rotation);
		camera->StartCameraShake(4.0f, 40.0f);
	}

	// ゲームオーバへ
	Game* game = FindGO<Game>("game");
	if (game != nullptr)
	{
		game->ChangeGameState(enGameState::GameOver);
	}

}


bool EnemyBase::IsInScreen() const
{
	Vector2 screenPos;
	g_camera3D->CalcScreenPositionFromWorldPosition(
		screenPos, m_position
	);

	const float DELETE_MARGIN = 200.0f;

	float halfWidth =
		g_graphicsEngine->GetFrameBufferWidth() * 0.5f
		+ DELETE_MARGIN;

	float halfHeight =
		g_graphicsEngine->GetFrameBufferHeight() * 0.5f
		+ DELETE_MARGIN;

	return
		screenPos.x >= -halfWidth &&
		screenPos.x <= halfWidth &&
		screenPos.y >= -halfHeight &&
		screenPos.y <= halfHeight;
}


void EnemyBase::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}