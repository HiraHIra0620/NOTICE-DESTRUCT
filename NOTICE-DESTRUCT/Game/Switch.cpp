#include "stdafx.h"
#include "Switch.h"
#include "Door.h"

bool Switch::Start()
{
	m_modelRender.Init("Assets/modelData/Props_Folder/ControlDevice.tkm");


	m_modelRender.SetTRS(m_position, m_rotation, m_scale);

	m_modelRender.Update();

	m_physicsStaticObject.CreateFromModel(
		m_modelRender.GetModel(), m_modelRender.GetModel().GetWorldMatrix());

	auto collision =
		m_physicsStaticObject.GetbtCollisionObject();

	collision->setUserIndex(4);
	collision->setUserPointer(this);

	return true;
}


void Switch::Update()
{

	m_modelRender.Update();
}

void Switch::ProcessTransitionPushIdleState()
{

	auto doors = FindGOs<Door>("door");

	for (auto door : doors)
	{
		if (m_switchNumber == door->GetNumber())
		{
			door->NotifyOpen();
			break;
		}
	}
}

void Switch::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}