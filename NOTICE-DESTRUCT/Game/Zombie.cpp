#include "stdafx.h"
#include "Zombie.h"
#include "Player.h"
#include "SEManager.h"
/// 
/// 敵1の設定
///
namespace
{
	int   ENEMY_HP      = 3;        // 体力
	float MOVE_SPEED    = 250.0;    // 移動速度
	float SIGHT_TIME    = 7.0f;     // 見失ってからの追跡時間
	float VIEW_DISTANCE = 2500.0f;  // 視認距離
	float FIELD_VIEW    = 130.0f;   // 視野角
	float EYE_HIGHT     = 100.0f;   // 目の高さ
};

bool Zombie::OnStart()
{
	// 体力設定
	m_hp = ENEMY_HP;
	
	// 視覚設定
	SetVision(
		VIEW_DISTANCE, 
		FIELD_VIEW,
		EYE_HIGHT);

	// 視界はON
	SetUseVision(true);

	// 3秒間追跡を続ける
	SetLostSightTime(3.0f);

	m_seManager = FindGO<SEManager>("seManager");
	m_breathSE = m_seManager->PlayLoopSE(0, m_position);

	return true;
}

void Zombie::Update()
{
	if (m_isDead)
	{
		m_modelRender.PlayAnimation(enAnimationClip_Dying, 0.2f);
	}
	else if (!m_isChasing)
	{
		m_modelRender.PlayAnimation(enAnimationClip_idle, 0.2f);
	}
	else if (m_isChasing)
	{
		m_modelRender.PlayAnimation(enAnimationClip_Run, 0.2f);
	}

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
			m_seManager->StopLoopSE(m_footstepSE);

			m_footstepSE = nullptr;
		}

		if (m_isDeathAnimationFinished && !IsInScreen())
		{
			m_physicsGhostObject.Release();
			DeleteGO(this);
		}
		return;
	}


	

	if (m_isJumscareStarted) return;

	// プレイヤーを視認できるか判定
	m_canSeePlayer = CanSeePlayer();

	// 追跡処理
	UpdateChase();
	

	///
	/// ゾンビ固有の更新処理
	///


	// プレイヤーを発見しているなら
	// 追跡していないなら終了

	if (!m_isChasing)
	{
		return;
	}
		
    // プレイヤーを取得
	Player* player = FindGO<Player>("player");

	if (player == nullptr)
	{
		return;
	}

	// 経路を更新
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
	
	
	m_isDeathAnimationFinished = true;
}