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

	if (m_isJumpscareCamera)
	{
		UpdateJumpscareCamera();
	}
	else
	{
		m_player = FindGO<Player>("player");
		if (m_player == nullptr)
		{
			return;
		}
		CameraMove();
	}

	UpdateCameraShake();

	g_camera3D->SetTarget(m_target);
	g_camera3D->SetPosition(m_position);
	g_camera3D->Update();
}

void MainCamera::CameraMove()
{
	if (m_player == nullptr)
	{
		return;
	}
	m_position = m_player->m_position;

	m_position.y += 290.0f;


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

void MainCamera::StartCameraShake(float duration, float power)
{
	m_shakeTimer = duration;
	m_shakeDuration = duration;
	m_shakePower = power;
}

void MainCamera::UpdateCameraShake()
{
	if (m_shakeTimer <= 0.0f)
	{
		return;
	}

	float deltaTime = g_gameTime->GetFrameDeltaTime();

	m_shakeTimer -= deltaTime;

	if (m_shakeTimer < 0.0f)
	{
		m_shakeTimer = 0.0f;
	}

	// 時間経過に応じて揺れを弱くすめE
	float shakeRate = m_shakeTimer / m_shakeDuration;

	Vector3 offset;
	offset.x = (rand() % 2001 - 1000) / 1000.0f * m_shakePower * shakeRate;
	offset.y = (rand() % 2001 - 1000) / 1000.0f * m_shakePower * shakeRate;
	offset.z = 0.0f;

	m_position += offset;
}

void MainCamera::StartJumpscareCamera(const Vector3& enemyPosition, Quaternion& enemyRotation)
{
	m_isJumpscareCamera = true;
	m_jumpscareTimer = 0.0f;

	// エネミーの顔�E位置
	m_jumpscareTarget = enemyPosition;
	m_jumpscareTarget.y += 350.0f;

	// エネミーの正面方向を取征E
	Vector3 forward = Vector3::AxisZ;
	enemyRotation.Apply(forward);

	// 正面方向にカメラを�E置
	m_jumpscareCameraPosition =
		m_jumpscareTarget + forward * 150.0f;
}

void MainCamera::UpdateJumpscareCamera()
{
	if (!m_isJumpscareCamera)
	{
		return;
	}

	float deltaTime = g_gameTime->GetFrameDeltaTime();

	m_jumpscareTimer += deltaTime;

	float t = m_jumpscareTimer / 0.5f;

	if (t > 1.0f)
	{
		t = 1.0f;
	}

	m_position.Lerp(
		t,
		m_position,
		m_jumpscareCameraPosition
	);

	m_target = m_jumpscareTarget;
}

void MainCamera::SetAngle(float targetAngle)
{
	m_angle += (targetAngle - m_angle) * 0.2;

	g_camera3D->SetViewAngle(m_angle);
}