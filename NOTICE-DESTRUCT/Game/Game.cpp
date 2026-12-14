#include "stdafx.h"
#include "Game.h"
#include "Player.h"
#include "MainCamera.h"
#include "Itme.h"
#include "ItmeManager.h"
#include "RevolverUI.h"
#include "Stage.h"
#include "GroundItme.h"]
#include "Ammo.h"
#include "Zombie.h"
#include "Door.h"
#include "Switch.h"

/// <summary>
/// 砂嵐のスプライト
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

	// 上入力
	if (g_pad[0]->IsTrigger(enButtonUp))
	{
		m_titleSelectedIndex--;

		if (m_titleSelectedIndex < 0)
		{
			m_titleSelectedIndex = 1;
		}
	}

	// 下入力
	if (g_pad[0]->IsTrigger(enButtonDown))
	{
		m_titleSelectedIndex++;

		if (m_titleSelectedIndex >= 2)
		{
			m_titleSelectedIndex = 0;
		}
	}

	// 選択枠の位置を更新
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
	/// ゲーム開始時の初期化
	/// 

	// 演出の順番を初期化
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

	m_player = NewGO<Player>(0, "player");
	m_player->SetPosition(
		Vector3(0.0f, 0.0f, 7000.0f)
	);

	m_enemyBase = NewGO<Zombie>(0, "zombie");
	m_enemyBase->SetNaviMesh(&m_stage->GetNaviMesh());
	m_enemyBase->SetPosition(
		Vector3(7000.0f, 0.0f, 6000.0f)
	);


	//レベルを構築する。
	m_levelRender.Init("Assets/level/MainLevel.tkl", [&](LevelObjectData& objData) {

		if (objData.ForwardMatchName(L"Door") == true) {

			auto door = NewGO<Door>(0,"door");

			//配置座標、スケール、回転を取得する。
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

			//後で削除するために、プッシュしておく。
			m_switchs.push_back(sw);

			sw->SetNumber(objData.number);

			//trueにすると、レベルの方でモデルが読み込まれない。
			return true;
		}
		return true;
		});

	///
	/// ライティング設定
	///
	
	// IBLを設定。(現在はなし。)
	g_renderingEngine->DisableIBLTextureForAmbient();

	// アンビエントライトを設定。
	g_renderingEngine->SetAmbient(Vector3(0.000001f, 0.000001f, 0.000001f));

	// ディレクションライトを設定。
	g_renderingEngine->SetDirectionLight(0, Vector3(0.0f, -1.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f));

	m_player = FindGO<Player>("player");

	//ポイントライトを作成する。
	PointLight* pointLight = new PointLight;
	pointLight->Init();
	Vector3 pointLightPosition = m_player->GetPosition();
	pointLightPosition.y += 100.0f;
	//ポイントライトの座標を設定する。
	pointLight->SetPosition(pointLightPosition);
	m_pointLightList.push_back(pointLight);


	//ポイントライトのパラメータを設定する。
	//ポイントライトの色。
	m_pointLightList[0]->SetColor(Vector3(0.005f, 0.005f, 0.005f));
	//ポイントライトの影響範囲。
	m_pointLightList[0]->SetRange(3500.0f);
	//ポイントライトの減衰率。
	m_pointLightList[0]->SetAffectPowParam(0.8f);
}


void Game::UpdateInGame()
{
	///
	/// ゲーム中はオブジェクトのモデルを更新
	/// 
	Vector3 pointLightPosition = m_player->GetPosition();
	pointLightPosition.y += 170.0f;

	for (auto pt : m_pointLightList) {
		pt->SetPosition(pointLightPosition);
		pt->Update();
	}

	//クリア判定
	if (CheckClear())
	{
		ChangeGameState(enGameState::Clear);
	
		return;
	}

	// selectボタンでメニューを開く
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
	// オブジェクト削除
	ObjectDelete();

	// タイトルに戻る
	ChangeGameState(enGameState::Title);
}


void Game::UpdateGameOver()
{
	switch (m_gameOverPhase)
	{
	default:
		break;

	case enGameOverPhase::Jumpscare:
		// ジャンプスケア
		CameraJumpscare();
		m_gameOverPhase = enGameOverPhase::Static;
		break;

	case enGameOverPhase::Static:
		// 砂嵐
		UIStatic();
		
		break;

	case enGameOverPhase::Delete:
		// オブジェクト削除
		ObjectDelete();
		//m_gameOverPhase = enGameOverPhase::OverMenu;
		break;

	case enGameOverPhase::OverMenu:
		// ゲームオーバーメニュー
		OverMenu();
			
		break;
	}

	// タイトルに戻る
	//ChangeGameState(enGameState::Title);
}


// ジャンプスケアのカメラ演出
void Game::CameraJumpscare()
{
	
}


// 砂嵐演出
void Game::UIStatic()
{
	float deltaTime = g_gameTime->GetFrameDeltaTime();

	m_gameOverTimer += deltaTime;
	m_staticTimer += deltaTime;

	// 0.05秒ごとに坐像を切り替える
	if (m_staticTimer >= 0.05f)
	{
		m_staticTimer -= 0.05f;

		m_staticIndex++;

		if (m_staticIndex >= 3)
		{
			m_staticIndex = 0;
		}
	}

	// 1秒かけて濃くする
	m_staticAlpha = m_gameOverTimer;

	// 不透明になったら
	if (m_staticAlpha > 1.0f)
	{
		// 次の処理へ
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
	// 敵を先に削除
	DeleteGO(m_enemyBase);
	m_enemyBase = nullptr;

	DeleteGO(m_player);
	m_player = nullptr;

	// ポイントライトを削除
	for (auto pt : m_pointLightList)
	{
		delete pt;
	}
	m_pointLightList.clear();

	// アイテム類を削除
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

	// ステージ関連を削除
	DeleteGO(m_stage);
	m_stage = nullptr;

	DeleteGO(m_mainCamera);
	m_mainCamera = nullptr;

	// 次の段階へ
	m_gameOverPhase = enGameOverPhase::OverMenu;
}  


// ゲームオーバー画面
void Game::OverMenu()
{
	m_selectFrame.SetScale(
		Vector3(1.0f, 1.0f, 1.0f)
	);

	// 上入力
	if (g_pad[0]->IsTrigger(enButtonUp))
	{
		m_overMenuSelectedIndex--;

		if (m_overMenuSelectedIndex < 0)
		{
			m_overMenuSelectedIndex = 1;
		}
	}
	
	// 下入力
	if (g_pad[0]->IsTrigger(enButtonDown))
	{
		m_overMenuSelectedIndex++;

		if (m_overMenuSelectedIndex >= 2)
		{
			m_overMenuSelectedIndex = 0;
		}
	}

	// 選択枠の位置を更新
	m_selectFrame.SetPosition(
		m_menuPosition[m_overMenuSelectedIndex + 2]
	);

	// 決定ボタン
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