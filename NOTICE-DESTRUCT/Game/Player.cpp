#include "stdafx.h"
#include "Player.h"
#include "SEManager.h"
bool Player::Start()
{
	characterController.Init(25.0f, 175.0f, m_position);
	characterController.GetRigidBody()->GetBody()->setUserIndex(0);

	m_seManager = FindGO<SEManager>("seManager");
	return true;
}

void Player::Update()
{

	stickL.x = g_pad[0]->GetLStickXF();
	stickL.z = g_pad[0]->GetLStickYF();

	Vector3 right = g_camera3D->GetRight();
	Vector3 forward = g_camera3D->GetForward();

	right *= stickL.x * 650.0f;
	forward *= stickL.z * 650.0f;

	m_moveSpeed = right + forward;
	m_moveSpeed.y = 0.0f;

	
	if (g_pad[0]->IsPress(enButtonRB1))
	{
		m_moveSpeed *= 1.7f;
	}
	else
	{
		m_moveSpeed *= 1.0f;
	}

	m_position = characterController.Execute(m_moveSpeed, 1.0f / 60.0f);

	// 足音の再生・停止
	bool isMoving = m_moveSpeed.Length() > 0.1f;

	if (m_seManager != nullptr)
	{
		if (isMoving)
		{
			if (m_footstepSE == nullptr)
			{
				m_footstepSE = m_seManager->PlayLoopSE(9, m_position);
			}
			else
			{
				m_seManager->UpdateLoopSEPosition(m_footstepSE, m_position);
			}

			// ダッシュボタン。
	        // ダッシュ中は足音の再生速度を上げる。
			if (g_pad[0]->IsPress(enButtonRB1))
			{
				m_footstepSE->SetFrequencyRatio(1.5f);
			}
			else
			{
				m_footstepSE->SetFrequencyRatio(1.0f);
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


void Player::SetPosition(Vector3 position)
{
	m_position.Set(position);
}


Vector3 Player::GetPosition() const
{
	return m_position;
}


void Player::Render(RenderContext&rc)
{
}