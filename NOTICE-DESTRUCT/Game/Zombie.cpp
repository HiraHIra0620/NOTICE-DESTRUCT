#include "stdafx.h"
#include "Zombie.h"
#include "Player.h"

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
	//アニメーションクリップのロード。
	//m_animClips[enAnimationClip_idle].Load("Assets/animData/zombieIdle.tka");
	
	//ループフラグを設定する。<-走りアニメーションはループフラグを設定していないので
	//ワンショット再生で停止する。
	//m_animClips[enAnimationClip_idle].SetLoopFlag(true);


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

	return true;
}

void Zombie::Update()
{
	if (m_isDead)
	{
		if (m_isDeathAnimationFinished && !IsInScreen())
		{
			DeleteGO(this);
		}
		return;
	}

	UpdateCommon();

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
		m_modelRender.PlayAnimation(enAnimationClip_idle, 0.2f); 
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

	m_modelRender.PlayAnimation(enAnimationClip_Run, 0.2f);
}


void Zombie::OnDead()
{
	m_isDeathAnimationFinished = true;
}