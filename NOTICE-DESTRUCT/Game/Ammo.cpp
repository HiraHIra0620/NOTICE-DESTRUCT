#include "stdafx.h"
#include "Ammo.h"
bool Ammo::Start()
{
	m_physicsGhostObject.CreateBox(m_position, Quaternion::Identity, Vector3::One * 1000.0f);
	//m_physicsGhostObject.GetbtCollisionObject().setUserIndex(2);
	physicsStaticObject.CreateFromModel(
		m_modelRender.GetModel(), m_modelRender.GetModel().GetWorldMatrix());
	auto& collision =
		m_physicsGhostObject.GetbtCollisionObject();

	collision.setUserIndex(3);
	collision.setUserPointer(this);

	return true;
}

void Ammo::Update()
{
	m_modelRender.SetPosition(m_position);
	m_modelRender.Update();
}

void Ammo::SetPosition(Vector3 position)
{
	m_position = position;
}

void Ammo::PickUp()
{
	DeleteGO(this);
}

void Ammo::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}