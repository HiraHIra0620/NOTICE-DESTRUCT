#include "stdafx.h"
#include "Player.h"

bool Player::Start()
{
	characterController.Init(25.0f, 175.0f, m_position);
	characterController.GetRigidBody()->GetBody()->setUserIndex(0);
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
		m_moveSpeed *= 1.9f;
	}

	m_position = characterController.Execute(m_moveSpeed, 1.0f / 60.0f);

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