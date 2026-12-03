#include "stdafx.h"
#include "GroundItme.h"
bool GroundItme::Start()
{

	m_physicsGhostObject.CreateBox(m_position, Quaternion::Identity, Vector3::One * 1000.0f);
	//m_physicsGhostObject.GetbtCollisionObject().setUserIndex(2);
	m_modelRender.SetShadowCasterFlag(false);

	auto& collision =
		m_physicsGhostObject.GetbtCollisionObject();

	collision.setUserIndex(2);
	collision.setUserPointer(this);
	
	return true;
}

void GroundItme::Update()
{

}

void GroundItme::SetPosition(Vector3 position)
{
	m_position = position;
}

void GroundItme::PickUp()
{
	DeleteGO(this);
}

void GroundItme::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}