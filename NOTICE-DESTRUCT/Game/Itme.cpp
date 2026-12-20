#include "stdafx.h"
#include "Itme.h"
#include "MainCamera.h"
#include "Player.h"
#include "EnemyBase.h"
#include "SEManager.h"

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
	if (m_player == nullptr)
	{
		return;
	}
	if (m_player == nullptr)
	{
		return;
	}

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

	// イージング処琁E
	//m_targetPosition += (m_ItmePosition - m_targetPosition) * 0.2f;
	
	// 目標座標を代入、E
	m_position =  m_ItmePosition;
}


void Itme::ItemRotation()
{
	m_mainCamera = FindGO<MainCamera>("mainCamera");
	if (m_mainCamera == nullptr)
	{
		return;
	}

	//カメラの方向に向ける、E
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

	//目標角度を代入、E
	m_rotation = m_yawRotation * m_pitchRotation;
}


//////////////////////////////////////
/// リボルバ�E関連の処琁E
/////////////////////////////////////
;

void Itme::EnjectCasing()
{
	bool hasCasing = false;

	for (int i = 0; i < MAX_AMMO; i++)
	{
		if (m_chambers[i] == ChamberState::Fired)
		{
			m_chambers[i] = ChamberState::Empty;
			hasCasing = true;
		}
	}

	// 排�Eする薬きょぁE��ある場合だけ音を鳴らす
	if (hasCasing)
	{
		SEManager* seManager = FindGO<SEManager>("seManager");

		if (seManager != nullptr)
		{
			seManager->PlaySE(6,m_ItmePosition);
		}
	}
}


bool Itme::LoadBullet(int chamberIndex)
{
	// 弾倁E
	if (chamberIndex < 0 || chamberIndex >= MAX_AMMO)
	{
		return false;
	}

	// 空の薬室出なければ裁E��できなぁE
	if (m_chambers[chamberIndex] != ChamberState::Empty)
	{
		return false;
	}

	m_chambers[chamberIndex] = ChamberState::Loaded;
	return true;
}

bool Itme::FireChamber(int chamberIndex)
{
	
	// 薬室番号が篁E��外なら何もしなぁE
	if (chamberIndex < 0 || chamberIndex >= MAX_AMMO)
	{
		return false;
	}

	// 弾が�Eってる場合だけ発砲できる
	if (m_chambers[chamberIndex] == ChamberState::Loaded)
	{
		m_pitch += 60.0f;
		
		// 弾(レイ)を飛�EぁE
		DamageRay();
		m_chambers[chamberIndex] = ChamberState::Fired;
	}

	// 次の薬室に移勁E
	// 空か空薬莢の場合でも同ぁE
	m_currentChamber = (chamberIndex + 1) % MAX_AMMO;

	return true;
}

void Itme::DamageRay()
{
	Vector3 rayStart = g_camera3D->GetPosition();
	rayStart.y += 20.0f;

	Vector3 forward = g_camera3D->GetForward();

	Vector3 rayEnd = rayStart + forward * 8000.0f;

	Vector3 hitPos;

	const btCollisionObject* hitObject = nullptr;

	// レイを飛�EぁE
	// 弾が当たったか
	bool isHit = PhysicsWorld::GetInstance()->RayTest(
		rayStart,
		rayEnd,
		hitPos,
		hitObject
	);

	// 当たらなかったか判定を取得できなぁE��めE
	if (!isHit || hitObject == nullptr)
	{
		return;
	}

	if (hitObject->getUserIndex() == 1)
	{
		// 当たった個別のインスタンスを取征E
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
	// 3DモチE���E�表示
	///

	m_modelRender.Draw(rc);
}
