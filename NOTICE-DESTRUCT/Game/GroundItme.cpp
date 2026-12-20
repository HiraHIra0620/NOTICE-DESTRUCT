#include "stdafx.h"
#include "GroundItme.h"
#include "SEManager.h"
#include "Game.h"

bool GroundItme::Start()
{
	m_modelRender.Init("Assets/modelData/PlayerItem/GroundItem.tkm");
	
	m_modelRender.SetTRS(m_position, m_rotation, m_scale);

	m_modelRender.Update();

	m_modelRender.SetShadowCasterFlag(false);

	m_physicsGhostObject.CreateBox(m_position, m_rotation, Vector3::One * 100.0f);

	auto& collision = m_physicsGhostObject.GetbtCollisionObject();
	collision.setUserIndex(2);
	collision.setUserPointer(this);

	m_seManager = FindGO<SEManager>("seManager");

	return true;
}

void GroundItme::Update()
{
	//m_modelRender.SetPosition(m_position);
	//m_modelRender.SetRotation(m_rotation);
	//m_modelRender.SetScale(m_scale);
	m_modelRender.Update();
}

void GroundItme::SetPosition(const Vector3& position)
{
	m_position = position;
}

void GroundItme::SetRotation(const Quaternion& rotation)
{
	m_rotation = rotation;
}

void GroundItme::SetScale(const Vector3& scale)
{
	m_scale = scale;
}

void GroundItme::PickUp()
{
	if (m_seManager != nullptr)
	{
		m_seManager->PlaySE(13, m_position, 2000.0f, 0.7f);
	}
	Game* game = FindGO<Game>("game");
	if (game != nullptr)
	{
		game->RemoveGroundItme(this);
	}
	DeleteGO(this);
}

void GroundItme::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}
