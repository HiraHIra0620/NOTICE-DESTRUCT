#include "stdafx.h"
#include "Door.h"
#include"Player.h"

bool Door::Start()
{
	// モデルの読み込み。
	m_modelRender[0].Init("Assets/modelData/Props_Folder/DoorFrame.tkm");
	m_modelRender[1].Init("Assets/modelData/Props_Folder/RightDoor.tkm");
	m_modelRender[2].Init("Assets/modelData/Props_Folder/LeftDoor.tkm");

	Player* player = FindGO<Player>("player");
	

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
	m_time += g_gameTime->GetFrameDeltaTime();

	if (m_time > 7.0f)
	{

		// 左右の扉の当たり判定を削除する。
		m_physicsStaticObject[1].Release();
		m_physicsStaticObject[2].Release();
		
		float openTime = m_time - 7.0f;

		if (openTime > 1.0f)
		{
			openTime = 1.0f;
			m_isOpened = true;
		}

		// ドアを左右にずらす。

		float move = 700.0f * openTime;

		m_position[1].x = m_startPosition[1].x + move;
		m_position[2].x = m_startPosition[2].x - move;
	}


	for (int i = 0;i < 3;i++)
	{
		m_modelRender[i].SetPosition(m_position[i]);

		m_modelRender[i].Update();
	}
}


void Door::Render(RenderContext& rc)
{
	for (int i = 0;i < 3;i++)
	{
		m_modelRender[i].Draw(rc); 
	}
}