#include "stdafx.h"
#include "Itme.h"
#include "MainCamera.h"
#include "Player.h"
#include "EnemyBase.h"

bool Itme::Start()
{
	
	m_modelRender.SetShadowCasterFlag(false);
	return true;
}

void Itme::Update()
{
	
	m_modelRender.SetTRS(m_position, m_rotation,m_scale);
	m_modelRender.Update();
}


void Itme::ItmePosition(float posX,float posY,float posZ)
{
	m_player = FindGO<Player>("player");

	Matrix cameraRotation = g_camera3D->GetCameraRotation();

	Vector3 right = Vector3::AxisX;
	Vector3 up = Vector3::AxisY;
	Vector3 forward = Vector3::AxisZ;

	cameraRotation.Apply(right);
	cameraRotation.Apply(up);
	cameraRotation.Apply(forward);
	
	right.Normalize();
	up.Normalize();
	forward.Normalize();
	

	m_ItmePosition = g_camera3D->GetPosition();
	
	m_ItmePosition += right * posX;
	m_ItmePosition -= up * posY;
	m_ItmePosition += forward * posZ;

	// イージング処理
	//m_targetPosition += (m_ItmePosition - m_targetPosition) * 0.2f;
	
	// 目標座標を代入。
	m_position =  m_ItmePosition;
}


void Itme::ItemRotation()
{
	m_mainCamera = FindGO<MainCamera>("mainCamera");

	//カメラの方向に向ける。
	m_targetYaw = m_mainCamera->m_yaw;
	m_targetPitch = m_mainCamera->m_pitch;

	m_yaw +=
		(m_targetYaw - m_yaw) *
		0.2f;
	
	m_pitch +=
		(m_targetPitch - m_pitch) *
		0.2f;


	m_yawRotation.SetRotationDegY(m_yaw);
	m_pitchRotation.SetRotationDegX(-m_pitch);

	//目標角度を代入。
	m_rotation = m_yawRotation * m_pitchRotation;
}


//////////////////////////////////////
/// リボルバー関連の処理
/////////////////////////////////////
;

void Itme::EnjectCasing()
{
	for (int i = 0;i < MAX_AMMO;i++)
	{
		if (m_chambers[i] == ChamberState::Fired)
		{
			m_chambers[i] = ChamberState::Empty;
		}
	}
}

bool Itme::LoadBullet(int chamberIndex)
{
	// 弾倉
	if (chamberIndex < 0 || chamberIndex >= MAX_AMMO)
	{
		return false;
	}

	// 空の薬室出なければ装填できない
	if (m_chambers[chamberIndex] != ChamberState::Empty)
	{
		return false;
	}

	m_chambers[chamberIndex] = ChamberState::Loaded;
	return true;
}

bool Itme::FireChamber(int chamberIndex)
{
	
	// 薬室番号が範囲外なら何もしない
	if (chamberIndex < 0 || chamberIndex >= MAX_AMMO)
	{
		return false;
	}

	// 弾が入ってる場合だけ発砲できる
	if (m_chambers[chamberIndex] == ChamberState::Loaded)
	{
		m_pitch += 60.0f;
		
		// 弾(レイ)を飛ばす
		DamageRay();
		m_chambers[chamberIndex] = ChamberState::Fired;
	}

	// 次の薬室に移動
	// 空か空薬莢の場合でも同じ
	m_currentChamber = (chamberIndex + 1) % MAX_AMMO;

	return true;
}

void Itme::DamageRay()
{
	Vector3 rayStart = g_camera3D->GetPosition();
	rayStart.y += 20.0f;

	Vector3 forward = g_camera3D->GetForward();

	Vector3 rayEnd = rayStart + forward * 2000.0f;

	Vector3 hitPos;
	const btCollisionObject* hitObject = nullptr;

	// レイを飛ばす
	// 弾が当たったか
	bool isHit = PhysicsWorld::GetInstance()->RayTest(
		rayStart,
		rayEnd,
		hitPos,
		hitObject
	);

	// 当たらなかったか判定を取得できないなら
	if (!isHit || hitObject == nullptr)
	{
		return;
	}

	if (hitObject->getUserIndex() == 1)
	{
		// 当たった個別のインスタンスを取得
		EnemyBase* enemy =
			static_cast<EnemyBase*>(hitObject->getUserPointer());

		if (enemy != nullptr)
		{
			enemy->TakeDamage(1);
		}
	}
}

void Itme::Render(RenderContext& rc)
{
	///
	// 3Dモデルｎ表示
	///

	m_modelRender.Draw(rc);
}