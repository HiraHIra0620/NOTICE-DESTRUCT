#include "stdafx.h"
#include "Switch.h"

bool Switch::Start()
{
	m_modelRender.Init("Assets/modelData/Props_Folder/ControlDevice.tkm");

	m_physicsStaticObject.CreateFromModel(
		m_modelRender.GetModel(), m_modelRender.GetModel().GetWorldMatrix());

	auto& collision =
		m_physicsStaticObject.GetbtCollisionObject();

	collision.setUserIndex(4);
	collision.setUserPointer(this);

	return true;
}


void Switch::Update()
{
	m_modelRender.SetPosition(m_position);
	m_modelRender.Update();
}


void Switch::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}