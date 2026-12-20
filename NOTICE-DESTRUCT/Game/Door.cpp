#include "stdafx.h"
#include "Door.h"
#include"Player.h"
#include "SEManager.h"

bool Door::Start()
{
	// モデルの読み込み。
	m_modelRender[0].Init("Assets/modelData/Props_Folder/DoorFrame.tkm");
	m_modelRender[1].Init("Assets/modelData/Props_Folder/RightDoor.tkm");
	m_modelRender[2].Init("Assets/modelData/Props_Folder/LeftDoor.tkm");

	Player* player = FindGO<Player>("player");
	m_seManager = FindGO<SEManager>("seManager");

	m_doorRotation = m_rotation;
	for (int i = 0;i < 3;i++)
	{
	
		m_startPosition[i] = m_position[i];
	
		m_modelRender[i].SetPosition(m_startPosition[i]);
	
		m_modelRender[i].SetShadowCasterFlag(false);	
	
		m_modelRender[i].Update(); 
	
		m_physicsStaticObject[i].CreateFromModel(
			m_modelRender[i].GetModel(), m_modelRender[i].GetModel().GetWorldMatrix());
	}

	return true;
}


void Door::Update()
{
	if (m_isOpening)
	{
		m_time += g_gameTime->GetFrameDeltaTime();


		// 左右の扉の当たり判定を削除する。
		m_physicsStaticObject[1].Release();
		m_physicsStaticObject[2].Release();


		if (m_time > 1.0f)
		{
			m_time = 1.0f;
			m_isOpened = true;
		}

		// ドアを左右にずらす。

		Vector3 right = Vector3::AxisX;
		m_doorRotation.Apply(right);
		m_doorRotation.Normalize();

		float move = 700.0f * m_time;

		m_position[1] = m_startPosition[1] + right* move;
		m_position[2] = m_startPosition[2] - right* move;
	}

	for (int i = 0;i < 3;i++)
	{
		m_modelRender[i].SetTRS(m_position[i], m_rotation, m_scale);

		m_modelRender[i].Update();
	}
}


void Door::NotifyOpen()
{
	if (m_isOpened || m_isOpening)
	{
		return;
	}
	m_seManager->PlaySE(12, m_position[0], 9000.0f, 0.7f);
	m_isOpening = true;
}


void Door::Render(RenderContext& rc)
{
	for (int i = 0;i < 3;i++)
	{
		m_modelRender[i].Draw(rc); 
	}
}