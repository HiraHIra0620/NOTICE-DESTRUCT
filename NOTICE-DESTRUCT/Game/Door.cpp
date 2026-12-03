#include "stdafx.h"
#include "Door.h"
#include"Player.h"

bool Door::Start()
{
	// モデルの読み込み。
	m_modelRender.Init("Assets/modelData/Door_Folder/Door.tkm");
	m_leftDoorModel.Init("Assets/modelData/Door_Folder/RightDoor.tkm");
	m_rightDoorModel.Init("Assets/modelData/Door_Folder/LeftDoor.tkm");

	Player* player = FindGO<Player>("player");

	m_framePosition = player->GetPosition();
	m_RightPosition = player->GetPosition();
	m_LeftPosition = player->GetPosition();

	m_physicsStaticObject[0].CreateFromModel(
		m_modelRender.GetModel(), m_modelRender.GetModel().GetWorldMatrix());


	m_modelRender.SetShadowCasterFlag(false);
	m_leftDoorModel.SetShadowCasterFlag(false);
	m_rightDoorModel.SetShadowCasterFlag(false);

	m_modelRender.Update();     // ドア枠
	m_leftDoorModel.Update();  // 左扉
	m_rightDoorModel.Update(); // 右扉

	return true;
}


void Door::Update()
{

	m_time += g_gameTime->GetFrameDeltaTime();

	if (m_time > 7.0f)
	{
		float openTime = m_time - 7.0f;

		if (openTime < 0.0f)
		{
			openTime = 0.0f;
		}
		if (openTime > 1.0f)
		{
			openTime = 1.0f;
			m_isOpened = true;

		}
		else {
			float move = 17.0f * openTime;

			m_RightPosition.x -= move;
			m_LeftPosition.x += move;
		}
	}


	m_modelRender.SetPosition(m_framePosition);
	m_leftDoorModel.SetPosition(m_LeftPosition);
	m_rightDoorModel.SetPosition(m_RightPosition);

	m_modelRender.Update();     // ドア枠
	m_leftDoorModel.Update();  // 左扉
	m_rightDoorModel.Update(); // 右扉
}


void Door::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);     // ドア枠
	m_leftDoorModel.Draw(rc);  // 左扉
	m_rightDoorModel.Draw(rc); // 右扉
}