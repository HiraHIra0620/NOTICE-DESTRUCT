#include "stdafx.h"
#include "Zombie.h"
#include "Player.h"

/// 
/// 敵1の設定
///
namespace
{
	int   ENEMY_HP      = 3;        // 体力
	float MOVE_SPEED    = 150.0;    // 移動速度
	float SIGHT_TIME    = 7.0f;     // 見失ってからの追跡時間
	float VIEW_DISTANCE = 1700.0f;  // 視認距離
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

	return true;
}

void Zombie::Update()
{
	UpdateCommon();

	if (m_isDead || m_isJumscareStarted) return;
	

	// プレイヤーを視認できるか判定
	m_canSeePlayer = CanSeePlayer();

	// 追跡処理
	UpdateChase();
	

	///
	/// ゾンビ固有の更新処理
	///


	// プレイヤーを発見しているなら
	// 追跡していないなら終了

	if (!m_isChasing) return;
		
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




	//// プレイヤーへの方向を計算
	//Vector3 direction = m_lastKnowPosition - m_position;

	//// 高さ方向には移動しない
	//direction.y = 0.0f;

	//// 距離を取得
	//float distance = direction.Length();

	//float deltaTime = g_gameTime->GetFrameDeltaTime();
	//

	//if (distance > 10.0f)
	//{
	//	// 方向を正規化
	//	direction.Normalize();
	//	
	//	float angle = atan2f(direction.x, direction.z);
	//	m_rotation.SetRotationY(angle);

	//	// 一定速度で移動
	//	m_position += direction * MOVE_SPEED * deltaTime;
	//}


	///
	/// 共通の更新処理を呼び出す
	///
	//UpdateCommon();
}


void Zombie::OnDead()
{

}