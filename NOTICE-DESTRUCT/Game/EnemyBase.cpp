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
	m_physicsGhostObject.CreateBox(m_position, m_rotation, Vector3(100.0f, 300.0f, 100.0f));

	m_modelRender.SetShadowCasterFlag(false);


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
	//// プレイヤーを視認できるか判定
	//m_canSeePlayer = CanSeePlayer();
	//
	//// 追跡処理
	//UpdateChase();

	Player* player = FindGO<Player>("player");
	Vector3 playerPos = player->GetPosition();

	Vector3 distance = playerPos - m_position;

	float length = distance.Length();

	// 一定範囲内ならジャンプスケア開始
	if (length <= 100.0f)
	{
		StartJumpscare();
	}

	// ヒットボックスの更新
	m_physicsGhostObject.SetPosition(m_position + Vector3(0.0f, 180.0f, 0.0f));
	m_physicsGhostObject.SetRotation(m_rotation);

	// モデル更新
	m_modelRender.SetRotation(m_rotation);
	m_modelRender.SetPosition(m_position);
	m_modelRender.SetScale(m_scale);
	m_modelRender.Update();
}


void EnemyBase::TakeDamage(int damage)
{
	// 死亡しているならそのまま返す
	if (m_isDead)
	{
		return;
	}

	m_hp -= damage;

	// HPが0なら死亡処理をする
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
	// 自身からプレイヤーへの方向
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

	Player* player = FindGO<Player>("player");

	if (player == nullptr)
	{
		return false;
	}

	Vector3 playerPosition = player->GetPosition();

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


	// 最初にあたった当たり判定がプレイヤーなら発見
	if (hitObject->getUserIndex() == 0)
	{
		return true;
	}

	//壁などなら発見してない
	return false;
}


void EnemyBase::UpdateChase() 
{
	Player* player = FindGO<Player>("player");

	if (m_canSeePlayer)
	{
		// プレイヤーを視認した
		m_isChasing = true;

		// 追跡時間をリセット
		m_lostSightTimer = 0.0f;

		// プレイヤーの位置を記憶
		m_lastKnowPosition = player->GetPosition();
	}
	else if (m_isChasing)
	{
		// 見失っている間加算
		m_lostSightTimer += g_gameTime->GetFrameDeltaTime();

		// 制限時間を超えたら追跡終了
		if (m_lostSightTimer >= m_lostSightLimit)
		{
			m_isChasing = false;
		}
	}
}


void EnemyBase::UpdatePath()
{
	// NaviMeshが設定されていない場合
	if (m_naviMesh == nullptr) return;

	// 最後に見たプレイヤーの位置
	Vector3 targetPosition = m_lastKnowPosition;

	// 最初.または目標位置が一定以上変化した場合
	Vector3 difference = targetPosition - m_lastPathTargetPosition;
	difference.y = 0.0f;

	// 精度、低ければ低いほど高い
	const float REPATH_DISTANCE = 100.0f;

	if (!m_isPathCreated || difference.Length() >= REPATH_DISTANCE)
	{
		// ナビメッシュ目標位置に移動する
		m_pathFinding.Execute(
			m_path,
			*m_naviMesh,
			m_position,
			targetPosition,
			PhysicsWorld::GetInstance(),
			50.0f,
			200.0f
		);

		m_lastPathTargetPosition = targetPosition;
		m_isPathCreated = !m_path.IsEmpty();
	}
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

	// 経路の目的地に到着したら
	if (isEnd)
	{
		m_isPathCreated = false;
		return;
	}

	// 移動方向に向きを合わせる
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
	// 繰り返し発動させない
	if (m_isJumscareStarted) return;

	m_isJumscareStarted = true;

	// ジャンプスケア処理
	MainCamera* camera = FindGO<MainCamera>("mainCamera");
	
	m_seManager->StopLoopSE(m_breathSE);
	m_breathSE = nullptr;

	m_seManager = FindGO<SEManager>("seManager");
	m_seManager->PlaySE(3, m_position,7000.0f);
	m_seManager->PlaySE(5, m_position,7000.0f);
	
	if (camera != nullptr)
	{
		camera->StartJumpscareCamera(m_position,m_rotation);
		camera->StartCameraShake(4.0f, 40.0f);
	}

	// ゲームオーバ処理
	Game* game = FindGO<Game>("game");
	game->ChangeGameState(enGameState::GameOver);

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