#include "stdafx.h"
#include "MainCamera.h"
#include "Player.h"
#include "Itme.h"

bool MainCamera::Start()
{
	g_camera3D->SetNear(10.0f);
	g_camera3D->SetFar(19000.0f);
	SetAngle(1.0f);

	m_moveSpeed = 2.5f;

	g_camera3D->SetPosition(m_position);

	return true;
}

void MainCamera::Update()
{
	m_player = FindGO<Player>("player");
	//m_itme = FindGO<Itme>("itme");
	
	/*Vector3 rayStart = g_camera3D->GetPosition();
	Vector3 forward = g_camera3D->GetForward();
	Vector3 rayEnd = rayStart + forward * 2000.0f;
	Vector3 hitPos;
    
	const btCollisionObject* hitObject = nullptr;

	if (PhysicsWorld::GetInstance()->RayTest(
		rayStart, rayEnd, hitPos ,hitObject))
	{
		if (hitObject->getUserIndex() == 2)
		{
			g_renderingEngine->SetAmbient(
				Vector3(0.0007f, 0.0005f, 0.0005f)
			);
		}
		
	}
	else
	{
		g_renderingEngine->SetAmbient(
			Vector3(0.0005f, 0.0005f, 0.0005f)
		);
	}*/

	CameraMove();

	g_camera3D->SetTarget(m_target);
	g_camera3D->SetPosition(m_position);
	g_camera3D->Update();
}

void MainCamera::CameraMove()
{
	m_position = m_player->m_position;

	m_position.y += 290.0f;
	//m_position.z = 250.0f;


	stickR.x += g_pad[0]->GetRStickXF() * m_moveSpeed;
	stickR.y += g_pad[0]->GetRStickYF() * m_moveSpeed;


	m_yaw = stickR.x;
	m_pitch = stickR.y;

	if (m_pitch >= m_maxPitch)
	{
		stickR.y = m_maxPitch;
	}
	if (m_pitch <= -m_maxPitch)
	{
		stickR.y = -m_maxPitch;
	}


	float yawRad = Math::DegToRad(m_yaw);
	float pitchRad = Math::DegToRad(m_pitch);

	float cosPitch = cosf(pitchRad);

	Vector3 targetDirection;

	targetDirection.x = sinf(yawRad) * cosPitch;
	targetDirection.y = sinf(pitchRad);
	targetDirection.z = cosf(yawRad) * cosPitch;

	targetDirection.Normalize();

	const float targetDistance = 200.0f;

	// もう表位置に代入
	m_target = m_position + (targetDirection * targetDistance);
}

void MainCamera::SetAngle(float targetAngle)
{
	m_angle += (targetAngle - m_angle) * 0.2;

	g_camera3D->SetViewAngle(m_angle);
}