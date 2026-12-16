#include "stdafx.h"
#include "Game.h"
#include "Player.h"
#include "MainCamera.h"
#include "Itme.h"
#include "ItmeManager.h"
#include "RevolverUI.h"
#include "Stage.h"
#include "GroundItme.h"
#include "Ammo.h"
#include "Zombie.h"
#include "Door.h"
#include "Switch.h"
#include "SEManager.h"

/// <summary>
/// 遐ょｵ舌・繧ｹ繝励Λ繧､繝・
/// </summary>
const char* staticFiles[3] =
{
	"Assets/modelData/UI_Folder/SnowNoise1.DDS",
	"Assets/modelData/UI_Folder/SnowNoise2.DDS",
	"Assets/modelData/UI_Folder/SnowNoise3.DDS"
};


bool Game::Start()
{
	m_gameState = enGameState::Title;
	m_seManager = NewGO<SEManager>(0, "seManager");

	m_modelRender.Init("Assets/modelData/TestObject.tkm");
	m_startSprite.Init("Assets/modelData/UI_Folder/Title.DDS",1000.0f,1100.0f);
	m_overMenuSprite.Init("Assets/modelData/UI_Folder/GameOver.DDS", 1100.0f, 1000.0f);
	m_selectFrame.Init("Assets/modelData/UI_Folder/Select.DDS",500.0f,500.0f);
	m_blackBoard.Init("Assets/modelData/UI_Folder/Blackboard.DDS", 4000.0f, 2000.0f);
	
	m_overMenuSprite.SetPosition(Vector3 (-400.0f,50.0f,0.0f));
	m_startSprite.SetPosition(Vector3(-560.0f,0.0f,0.0f));

	m_selectFrame.SetMulColor(
		Vector4(1.0f, 1.0f, 1.0f, 0.5f)
	);
	m_selectFrame.Update();

	for (int i = 0;i < 3;i++) {
		m_staticSprite[i].Init(staticFiles[i], 3000.0f, 1400.f);

		m_staticSprite[i].SetMulColor(
			Vector4(1.0f, 1.0f, 1.0f, 0.0f)
		);

		m_staticSprite[i].Update();
	}

	m_seManager = FindGO<SEManager>("seManager");

	return true;
}


void Game::Update()
{
	switch (m_gameState)
	{
	case enGameState::Title:
		UpdateTitle();
		break;
		
	case enGameState::InGame:
		UpdateInGame();
		break;

	case enGameState::Menu:
		InMenu();
		break;

	case enGameState::GameOver:

		UpdateGameOver();
		break;

	case enGameState::Clear:
		UpdateClear();
		break;

	default:
		break;
	}
}


void Game::UpdateTitle()
{
	m_selectFrame.SetScale(
		Vector3(3.5f, 2.0f, 1.0f)
	);

	// 荳雁・蜉・
	if (g_pad[0]->IsTrigger(enButtonUp))
	{
		m_titleSelectedIndex--;

		if (m_titleSelectedIndex < 0)
		{
			m_titleSelectedIndex = 1;
		}
	}

	// 荳句・蜉・
	if (g_pad[0]->IsTrigger(enButtonDown))
	{
		m_titleSelectedIndex++;

		if (m_titleSelectedIndex >= 2)
		{
			m_titleSelectedIndex = 0;
		}
	}

	// 驕ｸ謚樊棧縺ｮ菴咲ｽｮ繧呈峩譁ｰ
	m_selectFrame.SetPosition(
		m_menuPosition[m_titleSelectedIndex]
	);

	if (g_pad[0]->IsTrigger(enButtonB))
	{
		if (m_titleSelectedIndex == 0)
		{
			InStartGame();

			ChangeGameState(enGameState::InGame);
		}
		else if (m_titleSelectedIndex == 1)
		{

		}
	}

	m_blackBoard.Update();
	m_startSprite.Update();
	m_selectFrame.Update();

}


void Game::InStartGame()
{
	///
	/// 繧ｲ繝ｼ繝髢句ｧ区凾縺ｮ蛻晄悄蛹・
	/// 

	// 貍泌・縺ｮ鬆・分繧貞・譛溷喧
	m_gameOverPhase = enGameOverPhase::Jumpscare;
	
	

	m_gameOverTimer = 0.0f;
	m_staticTimer = 0.0f;
	m_staticAlpha = 0.0f;
	m_staticIndex = 0;
	m_jumpscareTimer = 0.0f;

	m_mainCamera = NewGO<MainCamera>(0, "mainCamera");
	m_itmeManager = NewGO<ItmeManager>(0, "itmeManager");

	m_stage = NewGO<Stage>(0, "stage");

	m_groundItme = NewGO<GroundItme>(0, "groundItme");
	m_groundItme->SetPosition(Vector3(0.0f, 0.0f, 7000.0f));


	for (int i = 0;i <= 2;i++)
	{
		m_ammo[i] = NewGO<Ammo>(0, "ammo");
		m_ammo[i]->SetPosition(Vector3(2000.0f + 2000 * i, 0.0f, 0.0f));
	}

	//繝ｬ繝吶Ν繧呈ｧ狗ｯ峨☆繧九・
	m_levelRender.Init("Assets/level/MainLevel.tkl", [&](LevelObjectData& objData) {

		if (objData.ForwardMatchName(L"Door") == true) {

			auto door = NewGO<Door>(0,"door");

			//驟咲ｽｮ蠎ｧ讓吶√せ繧ｱ繝ｼ繝ｫ縲∝屓霆｢繧貞叙蠕励☆繧九・
			for (int i = 0; i < 3; i++)
			{
				door->m_position[i] = objData.position;
			}

			door->m_scale = objData.scale;
			door->m_rotation = objData.rotation;
			
			//後で削除するために、プッシュしておく。
			m_doors.push_back(door);

			door->SetNumber(objData.number);

			//trueにすると、レベルの方でモデルが読み込まれない。
			return true;
		}
		else if (objData.ForwardMatchName(L"ControlDevic") == true) {

			auto sw = NewGO<Switch>(0,"switch");

			sw->m_position = objData.position;
			sw->m_scale = objData.scale;
			sw->m_rotation = objData.rotation;

			//蠕後〒蜑企勁縺吶ｋ縺溘ａ縺ｫ縲√・繝・す繝･縺励※縺翫￥縲・
			m_switchs.push_back(sw);

			sw->SetNumber(objData.number);

			//trueにすると、レベルの方でモデルが読み込まれない。
			return true;
		}
		else if (objData.EqualObjectName(L"Player") == true)
		{
			auto player = NewGO<Player>(0, "player");

			player->m_position = objData.position;
			player->m_rotation = objData.rotation;
			m_player = player;

			return true;
		}
		else if (objData.EqualObjectName(L"Enemy") == true || objData.EqualObjectName(L"Zombie") == true)
		{
			// EnemyBase縺ｯ謚ｽ雎｡繧ｯ繝ｩ繧ｹ縺ｪ縺ｮ縺ｧ逕滓・縺ｧ縺阪↑縺・ょ・菴薙け繝ｩ繧ｹ(Zombie)繧堤函謌舌☆繧九・
			auto zombie = NewGO<Zombie>(0, "zombie");

			zombie->m_position = objData.position;
			zombie->m_scale = objData.scale * 1.5f;
			zombie->m_rotation = objData.rotation;
			zombie->SetNaviMesh(&m_stage->GetNaviMesh());

			m_enemyBase.push_back(zombie);

			return true;
		}
		return true;
		});

	///
	/// 繝ｩ繧､繝・ぅ繝ｳ繧ｰ險ｭ螳・
	///
	
	// IBL繧定ｨｭ螳壹・迴ｾ蝨ｨ縺ｯ縺ｪ縺励・
	g_renderingEngine->DisableIBLTextureForAmbient();

	// 繧｢繝ｳ繝薙お繝ｳ繝医Λ繧､繝医ｒ險ｭ螳壹・
	g_renderingEngine->SetAmbient(Vector3(0.000001f, 0.000001f, 0.000001f));

	// 繝・ぅ繝ｬ繧ｯ繧ｷ繝ｧ繝ｳ繝ｩ繧､繝医ｒ險ｭ螳壹・
	g_renderingEngine->SetDirectionLight(0, Vector3(0.0f, -1.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f));

	m_player = FindGO<Player>("player");

	//繝昴う繝ｳ繝医Λ繧､繝医ｒ菴懈・縺吶ｋ縲・
	PointLight* pointLight = new PointLight;
	pointLight->Init();
	Vector3 pointLightPosition = m_player->GetPosition();
	pointLightPosition.y += 100.0f;
	//繝昴う繝ｳ繝医Λ繧､繝医・蠎ｧ讓吶ｒ險ｭ螳壹☆繧九・
	pointLight->SetPosition(pointLightPosition);
	m_pointLightList.push_back(pointLight);


	//繝昴う繝ｳ繝医Λ繧､繝医・繝代Λ繝｡繝ｼ繧ｿ繧定ｨｭ螳壹☆繧九・
	//繝昴う繝ｳ繝医Λ繧､繝医・濶ｲ縲・
	m_pointLightList[0]->SetColor(Vector3(0.005f, 0.005f, 0.005f));
	//繝昴う繝ｳ繝医Λ繧､繝医・蠖ｱ髻ｿ遽・峇縲・
	m_pointLightList[0]->SetRange(3500.0f);
	//繝昴う繝ｳ繝医Λ繧､繝医・貂幄｡ｰ邇・・
	m_pointLightList[0]->SetAffectPowParam(0.8f);

	m_BGM = m_seManager->PlayLoopSE(1, m_player->GetPosition());
}


void Game::UpdateInGame()
{
	///
	/// 繧ｲ繝ｼ繝荳ｭ縺ｯ繧ｪ繝悶ず繧ｧ繧ｯ繝医・繝｢繝・Ν繧呈峩譁ｰ
	///
	
	Vector3 pointLightPosition = m_player->GetPosition();
	pointLightPosition.y += 170.0f;

	for (auto pt : m_pointLightList) {
		pt->SetPosition(pointLightPosition);
		pt->Update();
	}

	m_seManager->UpdateLoopSEPosition(m_BGM, m_player->GetPosition());

	//繧ｯ繝ｪ繧｢蛻､螳・
	if (CheckClear())
	{
		ChangeGameState(enGameState::Clear);
	
		return;
	}

	// select繝懊ち繝ｳ縺ｧ繝｡繝九Η繝ｼ繧帝幕縺・
	if (g_pad[0]->IsTrigger(enButtonSelect)){

		ChangeGameState(enGameState::Menu);
	}
}


void Game::InMenu()
{
	if (g_pad[0]->IsTrigger(enButtonSelect)) {

		ChangeGameState(enGameState::InGame);
	}
}


bool Game::CheckClear()
{
	Vector3 playerPosition = m_player->GetPosition();

	Vector3 diff = playerPosition - m_clearPosition;

	float distanceSq = diff.LengthSq();

	if (distanceSq < m_clearDistance * m_clearDistance)
	{
		ChangeGameState(enGameState::Clear);
		
		return true;
	}

	m_modelRender.SetPosition(m_clearPosition);
	m_modelRender.Update();
	
	return false;
}


void Game::UpdateClear()
{
	// 繧ｪ繝悶ず繧ｧ繧ｯ繝亥炎髯､
	ObjectDelete();

	// 繧ｿ繧､繝医Ν縺ｫ謌ｻ繧・
	ChangeGameState(enGameState::Title);
}


void Game::UpdateGameOver()
{
	switch (m_gameOverPhase)
	{
	default:
		break;

	case enGameOverPhase::Jumpscare:
		// 繧ｸ繝｣繝ｳ繝励せ繧ｱ繧｢
		CameraJumpscare();
		m_gameOverPhase = enGameOverPhase::Static;
		break;

	case enGameOverPhase::Static:
		// 遐ょｵ・
		UIStatic();
		
		break;

	case enGameOverPhase::Delete:
		// 繧ｪ繝悶ず繧ｧ繧ｯ繝亥炎髯､
		ObjectDelete();
		//m_gameOverPhase = enGameOverPhase::OverMenu;
		break;

	case enGameOverPhase::OverMenu:
		// 繧ｲ繝ｼ繝繧ｪ繝ｼ繝舌・繝｡繝九Η繝ｼ
		OverMenu();
			
		break;
	}

	// 繧ｿ繧､繝医Ν縺ｫ謌ｻ繧・
	//ChangeGameState(enGameState::Title);
}


// 繧ｸ繝｣繝ｳ繝励せ繧ｱ繧｢縺ｮ繧ｫ繝｡繝ｩ貍泌・
void Game::CameraJumpscare()
{
	
}


// 遐ょｵ先ｼ泌・
void Game::UIStatic()
{
	float deltaTime = g_gameTime->GetFrameDeltaTime();

	m_gameOverTimer += deltaTime;
	m_staticTimer += deltaTime;

	// 0.05遘偵＃縺ｨ縺ｫ蝮仙ワ繧貞・繧頑崛縺医ｋ
	if (m_staticTimer >= 0.05f)
	{
		m_staticTimer -= 0.05f;

		m_staticIndex++;

		if (m_staticIndex >= 3)
		{
			m_staticIndex = 0;
		}
	}

	// 1遘偵°縺代※豼・￥縺吶ｋ
	m_staticAlpha = m_gameOverTimer;

	// 荳埼乗・縺ｫ縺ｪ縺｣縺溘ｉ
	if (m_staticAlpha > 1.0f)
	{
		// 谺｡縺ｮ蜃ｦ逅・∈
		m_staticAlpha = 1.0f;
		m_gameOverPhase = enGameOverPhase::Delete;
	}

	// 現在の画像だけ表示する
	m_staticSprite[m_staticIndex].SetMulColor(
		Vector4(1.0f, 1.0f, 1.0f, m_staticAlpha)
	);

	m_staticSprite[m_staticIndex].Update();
}  


// オブジェクト削除
void Game::ObjectDelete()
{
	m_seManager->StopAllSE();

	// 敵を先に削除
	//プッシュしたオブジェクトを削除していく。
	for (auto enemyBase : m_enemyBase)
	{
		DeleteGO(enemyBase);
	}
	for (auto door : m_doors)
	{
		DeleteGO(door);
	}
	for (auto sw : m_switchs)
	{
		DeleteGO(sw);
	}
	

	DeleteGO(m_player);
	m_player = nullptr;

	// ポイントライトを削除
	for (auto pt : m_pointLightList)
	{
		delete pt;
	}
	m_pointLightList.clear();

	// 繧｢繧､繝・Β鬘槭ｒ蜑企勁
	DeleteGO(m_itmeManager);
	m_itmeManager = nullptr;

	DeleteGO(m_itme);
	m_itme = nullptr;

	DeleteGO(m_revolverUI);
	m_revolverUI = nullptr;

	for (int i = 0; i < 3; i++)
	{
		DeleteGO(m_ammo[i]);
		m_ammo[i] = nullptr;
	}

	DeleteGO(m_groundItme);
	m_groundItme = nullptr;

	// 繧ｹ繝・・繧ｸ髢｢騾｣繧貞炎髯､
	DeleteGO(m_stage);
	m_stage = nullptr;

	DeleteGO(m_mainCamera);
	m_mainCamera = nullptr;

	// 谺｡縺ｮ谿ｵ髫弱∈
	m_gameOverPhase = enGameOverPhase::OverMenu;
}  


// 繧ｲ繝ｼ繝繧ｪ繝ｼ繝舌・逕ｻ髱｢
void Game::OverMenu()
{
	m_selectFrame.SetScale(
		Vector3(1.0f, 1.0f, 1.0f)
	);

	// 荳雁・蜉・
	if (g_pad[0]->IsTrigger(enButtonUp))
	{
		m_overMenuSelectedIndex--;

		if (m_overMenuSelectedIndex < 0)
		{
			m_overMenuSelectedIndex = 1;
		}
	}
	
	// 荳句・蜉・
	if (g_pad[0]->IsTrigger(enButtonDown))
	{
		m_overMenuSelectedIndex++;

		if (m_overMenuSelectedIndex >= 2)
		{
			m_overMenuSelectedIndex = 0;
		}
	}

	// 驕ｸ謚樊棧縺ｮ菴咲ｽｮ繧呈峩譁ｰ
	m_selectFrame.SetPosition(
		m_menuPosition[m_overMenuSelectedIndex + 2]
	);

	// 豎ｺ螳壹・繧ｿ繝ｳ
	if (g_pad[0]->IsTrigger(enButtonB))
	{
		switch (m_overMenuSelectedIndex)
		{
		case 0:
			// REWIND
			InStartGame();
			ChangeGameState(enGameState::InGame);
			break;

		case 1:
			// EXIT
			ChangeGameState(enGameState::Title);
			break;
		}
	}

	m_blackBoard.Update();
	m_overMenuSprite.Update();
	m_selectFrame.Update();
} 


void Game::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);

	if (m_gameState == enGameState::Title)
	{
		m_blackBoard.Draw(rc);
		m_startSprite.Draw(rc);
		m_selectFrame.Draw(rc);
	}

	if (m_gameState == enGameState::GameOver)
	{
		if (m_gameOverPhase == enGameOverPhase::Static)
		{
			m_staticSprite[m_staticIndex].Draw(rc);
		}

		if (m_gameOverPhase == enGameOverPhase::Delete)
		{
			m_blackBoard.Draw(rc);
		}

		if (m_gameOverPhase == enGameOverPhase::OverMenu)
		{
			m_blackBoard.Draw(rc);
			m_overMenuSprite.Draw(rc);
			m_selectFrame.Draw(rc);
		}
	}
}