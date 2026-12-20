#include "stdafx.h"
#include "Switch.h"
#include "Door.h"
#include "SEManager.h"

bool Switch::Start()
{
	m_modelRender.Init("Assets/modelData/Props_Folder/ControlDevice.tkm");


	m_modelRender.SetTRS(m_position, m_rotation, m_scale);

	m_modelRender.Update();

	m_modelRender.SetShadowCasterFlag(false);

	m_physicsStaticObject.CreateFromModel(
		m_modelRender.GetModel(), m_modelRender.GetModel().GetWorldMatrix());

	auto collision =
		m_physicsStaticObject.GetbtCollisionObject();

	collision->setUserIndex(4);
	collision->setUserPointer(this);

	m_seManager = FindGO<SEManager>("seManager");

	return true;
}


void Switch::Update()
{

	m_modelRender.Update();
}

void Switch::ProcessTransitionPushIdleState()
{
	m_seManager->PlaySE(11, m_position, 2000.0f, 0.7f);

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