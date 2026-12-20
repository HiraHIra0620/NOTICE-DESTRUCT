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

namespace
{
	// タイトル→ゲーム開始時のロードを段階的に進めるための状態
	// （重い処理を1フレームにまとめず、ロード画面を表示してから進行する）
}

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
	m_startSprite.Init("Assets/modelData/UI_Folder/Title.DDS", 1000.0f, 1100.0f);
	m_instructionSprite.Init("Assets/modelData/UI_Folder/CONSTANT.DDS", 1180.0f, 620.0f);
	m_instructionSprite.SetPosition(Vector3(420.0f, 200.0f, 0.0f));
	m_instructionSprite.Update();
	m_overMenuSprite.Init("Assets/modelData/UI_Folder/GameOver.DDS", 1100.0f, 1000.0f);
	m_selectFrame.Init("Assets/modelData/UI_Folder/Select.DDS", 500.0f, 500.0f);
	m_blackBoard.Init("Assets/modelData/UI_Folder/Blackboard.DDS", 4000.0f, 2000.0f);
	m_blackBoard.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 1.0f));
	m_blackBoard.Update();

	m_overMenuSprite.SetPosition(Vector3(-400.0f, 50.0f, 0.0f));
	m_startSprite.SetPosition(Vector3(-560.0f, 0.0f, 0.0f));

	m_selectFrame.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.5f));
	m_selectFrame.Update();

	for (int i = 0; i < 3; i++) {
		m_staticSprite[i].Init(staticFiles[i], 3000.0f, 1400.f);
		m_staticSprite[i].SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.0f));
		m_staticSprite[i].Update();
	}

	// ロード画面用フォント
	m_loadingFont.SetText(L"NOW LOADING");
	m_loadingFont.SetPosition(-220.0f, 40.0f, 0.0f);
	m_loadingFont.SetScale(1.2f);
	m_loadingFont.SetColor(1.0f, 1.0f, 1.0f, 1.0f);

	m_loadingTipFont.SetText(L"Please wait...");
	m_loadingTipFont.SetPosition(-140.0f, -40.0f, 0.0f);
	m_loadingTipFont.SetScale(0.7f);
	m_loadingTipFont.SetColor(0.8f, 0.8f, 0.8f, 1.0f);

	// Clear screen fonts
	m_clearMainFont.SetText(L"VIDEO PLAYBACK ENDED");
	m_clearMainFont.SetPosition(-420.0f, 140.0f, 0.0f);
	m_clearMainFont.SetScale(2.0f);
	m_clearMainFont.SetColor(0.4f, 1.0f, 0.4f, 1.0f);

	m_clearBackFont.SetText(L"BACK TO TITLE");
	m_clearBackFont.SetPosition(-160.0f, -100.0f, 0.0f);
	m_clearBackFont.SetScale(1.2f);
	m_clearBackFont.SetColor(0.4f, 1.0f, 0.4f, 1.0f);

	return true;
}


void Game::Update()
{
	switch (m_gameState)
	{
	case enGameState::Title:
		UpdateTitle();
		break;

	case enGameState::Loading:
		UpdateLoading();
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
	m_selectFrame.SetScale(Vector3(3.5f, 2.0f, 1.0f));

	// 上
	if (g_pad[0]->IsTrigger(enButtonUp))
	{
		m_titleSelectedIndex--;
		if (m_titleSelectedIndex < 0)
		{
			m_titleSelectedIndex = 1;
		}
	}

	// 下
	if (g_pad[0]->IsTrigger(enButtonDown))
	{
		m_titleSelectedIndex++;
		if (m_titleSelectedIndex >= 2)
		{
			m_titleSelectedIndex = 0;
		}
	}

	// 選択枠の位置を更新
	m_selectFrame.SetPosition(m_menuPosition[m_titleSelectedIndex]);

	if (g_pad[0]->IsTrigger(enButtonB) || g_pad[0]->IsTrigger(enButtonA))
	{
		if (m_titleSelectedIndex == 0)
		{
			// ロード画面を出してから段階的にゲーム開始処理を行う
			StartNewGameLoad();
		}
		else if (m_titleSelectedIndex == 1)
		{
			// 操作説明画像の表示/非表示を切り替え
			m_showInstructionImage = !m_showInstructionImage;
		}
	}

	m_blackBoard.Update();
	m_startSprite.Update();
	m_instructionSprite.Update();
	m_selectFrame.Update();
}


void Game::StartLoading()
{
	StartNewGameLoad();
}

void Game::StartNewGameLoad()
{
	// クリア地点/アイテムをリセット(レベルに配置があれば上書き/生成される)
	m_hasClearPoint = false;
	m_clearTransitionDelayFrames = 0;
	m_clearFadeTimer = 0.0f;
	m_isClearFadeDone = false;
	m_clearSelectedIndex = 0;
	m_blackBoard.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 1.0f));
	m_blackBoard.Update();
	m_ammos.clear();
	m_groundItmes.clear();

	// 状態初期化
	m_gameOverPhase = enGameOverPhase::Jumpscare;
	m_gameOverTimer = 0.0f;
	m_staticTimer = 0.0f;
	m_staticAlpha = 0.0f;
	m_staticIndex = 0;
	m_jumpscareTimer = 0.0f;

	// ロード画面の初期化
	m_loadStep = enLoadStep_CreateCore;
	m_loadingDotTimer = 0.0f;
	m_loadingDotCount = 0;
	m_waitOneFrameForLoadingDraw = true;
	m_loadingFont.SetText(L"NOW LOADING");
	m_loadingTipFont.SetText(L"Preparing...");

	ChangeGameState(enGameState::Loading);
}

void Game::UpdateLoading()
{
	// ドットアニメーション
	m_loadingDotTimer += g_gameTime->GetFrameDeltaTime();
	if (m_loadingDotTimer >= 0.35f)
	{
		m_loadingDotTimer = 0.0f;
		m_loadingDotCount = (m_loadingDotCount + 1) % 4;
	}

	const wchar_t* dots[] = { L"", L".", L"..", L"..." };
	wchar_t text[64];
	swprintf_s(text, L"NOW LOADING%s", dots[m_loadingDotCount]);
	m_loadingFont.SetText(text);

	// 最初の1フレームは描画を優先して、ロード画面を見せる
	if (m_waitOneFrameForLoadingDraw)
	{
		m_waitOneFrameForLoadingDraw = false;
		return;
	}

	ExecuteLoadStep();
}

void Game::ExecuteLoadStep()
{
	switch (m_loadStep)
	{
	case enLoadStep_CreateCore:
		// カメラ・マネージャ・ステージ等を先に生成
		m_mainCamera = NewGO<MainCamera>(0, "mainCamera");
		m_itmeManager = NewGO<ItmeManager>(0, "itmeManager");
		m_stage = NewGO<Stage>(0, "stage");

		// Ammo/GroundItem/ClearPoint はレベル(MainLevel.tkl)側の配置を使用する。
		// (レベルに無い場合のフォールバックは必要ならここに追加)

		m_loadingTipFont.SetText(L"Building level...");
		m_loadStep = enLoadStep_Level;
		break;

	case enLoadStep_Level:
		// レベル構築（重い処理）: ロード画面表示後に実行する
		m_levelRender.Init("Assets/level/MainLevel.tkl", [&](LevelObjectData& objData) {

			if (objData.ForwardMatchName(L"Door") == true) {

				auto door = NewGO<Door>(0, "door");

				// 配置座標、スケール、回転を取得する。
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

				auto sw = NewGO<Switch>(0, "switch");

				sw->m_position = objData.position;
				sw->m_scale = objData.scale;
				sw->m_rotation = objData.rotation;

				//後で削除するために、プッシュしておく。
				m_switchs.push_back(sw);

				sw->SetNumber(objData.number);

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
				// EnemyBaseは抽象クラスなので生成できない。具体クラス(Zombie)を生成する。
				auto zombie = NewGO<Zombie>(0, "zombie");

				Vector3 scale = objData.scale * 1.5f;
				const bool invalidScale =
					(fabsf(scale.x) < 0.001f || fabsf(scale.y) < 0.001f || fabsf(scale.z) < 0.001f);
				if (invalidScale)
				{
					// レベル側でスケール未設定の場合のデフォルト
					scale = Vector3::One * 2.0f;
				}

				zombie->m_position = objData.position;
				zombie->m_scale = scale;
				zombie->m_rotation = objData.rotation;
				zombie->SetNaviMesh(&m_stage->GetNaviMesh());

				m_enemyBase.push_back(zombie);

				return true;
			}
			else if (objData.EqualObjectName(L"ClearPoint") == true || objData.ForwardMatchName(L"ClearPoint") == true)
			{
				m_clearPosition = objData.position;
				m_hasClearPoint = true;
				return true;
			}
			else if (objData.EqualObjectName(L"Ammo") == true || objData.ForwardMatchName(L"Ammo") == true)
			{
				auto ammo = NewGO<Ammo>(0, "ammo");
				ammo->m_position=(objData.position);
				ammo->m_rotation=(objData.rotation);
				// レベル側スケールが極端/不正だと見えないことがあるため、まず等倍で表示する
				ammo->m_scale = (Vector3::One * 7.0f);
				m_ammos.push_back(ammo);
				return true;
			}
			else if (objData.EqualObjectName(L"GroundItem") == true || objData.ForwardMatchName(L"GroundItem") == true
				|| objData.EqualObjectName(L"GroundItme") == true || objData.ForwardMatchName(L"GroundItme") == true)
			{
				auto groundItem = NewGO<GroundItme>(0, "groundItme");
				groundItem->m_position = (objData.position);
				groundItem->m_rotation = (objData.rotation);
				// レベル側スケールが極端/不正だと見えないことがあるため、まず等倍で表示する
				groundItem->m_scale = (Vector3::One * 7.0f);
				m_groundItmes.push_back(groundItem);
				return true;
			}
			return true;
		});

		m_loadingTipFont.SetText(L"Finalizing...");
		m_loadStep = enLoadStep_LightAndSound;
		break;

	case enLoadStep_LightAndSound:
		// ライティング等
		g_renderingEngine->DisableIBLTextureForAmbient();
		g_renderingEngine->SetAmbient(Vector3(0.000001f, 0.000001f, 0.000001f));
		g_renderingEngine->SetDirectionLight(0, Vector3(0.0f, -1.0f, 0.0f), Vector3(0.0f, 0.0f, 0.0f));

		if (m_player == nullptr)
		{
			m_player = FindGO<Player>("player");
		}

		//ポイントライトの作成（1つだけ）
		if (m_pointLightList.empty())
		{
			PointLight* pointLight = new PointLight;
			pointLight->Init();
			m_pointLightList.push_back(pointLight);
		}

		if (m_player != nullptr && !m_pointLightList.empty())
		{
			Vector3 pointLightPosition = m_player->GetPosition();
			pointLightPosition.y += 100.0f;
			m_pointLightList[0]->SetPosition(pointLightPosition);
			m_pointLightList[0]->SetColor(Vector3(0.005f, 0.005f, 0.005f));
			m_pointLightList[0]->SetRange(3500.0f);
			m_pointLightList[0]->SetAffectPowParam(0.8f);
			m_pointLightList[0]->Update();

			// BGM開始（ロード完了時のみ）
			if (m_BGM == nullptr && m_seManager != nullptr)
			{
				m_BGM = m_seManager->PlayLoopSE(1, m_player->GetPosition(), 2000.0f, 0.05);
			}
		}

		m_loadStep = enLoadStep_Done;
		break;

	case enLoadStep_Done:
	default:
		ChangeGameState(enGameState::InGame);
		break;
	}
}


void Game::InStartGame()
{
	// 互換用（旧呼び出し経路）。通常は StartNewGameLoad() + UpdateLoading() を使用。
	StartNewGameLoad();
	while (m_gameState == enGameState::Loading)
	{
		// ここは通常通らない想定だが、念のため1ステップずつ進める
		m_waitOneFrameForLoadingDraw = false;
		ExecuteLoadStep();
	}
}


void Game::UpdateInGame()
{
	if (m_player == nullptr)
	{
		m_player = FindGO<Player>("player");
		if (m_player == nullptr)
		{
			return;
		}
	}

	// ポイントライトはプレイヤー位置に追従（1つだけ）
	Vector3 pointLightPosition = m_player->GetPosition();
	pointLightPosition.y += 170.0f;
	for (auto pt : m_pointLightList) {
		pt->SetPosition(pointLightPosition);
		pt->Update();
	}

	if (m_seManager != nullptr && m_BGM != nullptr)
	{
		m_seManager->UpdateLoopSEPosition(m_BGM, m_player->GetPosition());
	}

	//クリア判定
	if (CheckClear())
	{
		return;
	}

	// selectボタンでメニューへ
	if (g_pad[0]->IsTrigger(enButtonSelect)) {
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
	if (m_player == nullptr)
	{
		return false;
	}

	Vector3 playerPosition = m_player->GetPosition();
	Vector3 diff = playerPosition - m_clearPosition;
	float distanceSq = diff.LengthSq();

	if (distanceSq < m_clearDistance * m_clearDistance)
	{
		// クリア判定フレームでは状態遷移だけ行い、削除は次フレームに遅らせる
		// (同フレーム内で他オブジェクトが削除済みPlayerを参照するのを防ぐ)
		m_clearTransitionDelayFrames = 2;
		// 暗転を開始する
		m_isClearFadeDone = false;
		m_clearSelectedIndex = 0;
		m_clearFadeTimer = 0.0f;
		m_blackBoard.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 0.0f));
		m_blackBoard.Update();
		ChangeGameState(enGameState::Clear);
		return true;
	}

	return false;
}


void Game::UpdateClear()
{
	// Fade to black, then delete objects (same delete process as game over), then show clear menu.
	const float clearFadeDuration = 1.5f;
	float deltaTime = g_gameTime->GetFrameDeltaTime();

	if (!m_isClearFadeDone)
	{
		m_clearFadeTimer += deltaTime;
		float fadeAlpha = m_clearFadeTimer / clearFadeDuration;
		if (fadeAlpha > 1.0f) { fadeAlpha = 1.0f; }
		if (fadeAlpha < 0.0f) { fadeAlpha = 0.0f; }

		m_blackBoard.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, fadeAlpha));
		m_blackBoard.Update();

		// Delete after fade completes (ObjectDelete is shared with GameOver).
		if (m_clearFadeTimer >= clearFadeDuration)
		{
			ObjectDelete();
			m_clearFadeTimer = 0.0f;
			m_isClearFadeDone = true;
			m_clearSelectedIndex = 0;

			// Keep screen black for clear menu.
			m_blackBoard.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 1.0f));
			m_blackBoard.Update();
		}
		return;
	}

	// Clear menu: only "Back to Title"
	m_selectFrame.SetScale(Vector3(2.6f, 1.1f, 1.0f));
	m_selectFrame.SetPosition(Vector3(0.0f, -120.0f, 0.0f));
	m_selectFrame.Update();
	m_blackBoard.Update();

	if (g_pad[0]->IsTrigger(enButtonB) || g_pad[0]->IsTrigger(enButtonA))
	{
		m_isClearFadeDone = false;
		m_clearFadeTimer = 0.0f;
		m_blackBoard.SetMulColor(Vector4(1.0f, 1.0f, 1.0f, 1.0f));
		m_blackBoard.Update();
		ChangeGameState(enGameState::Title);
	}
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
		// ノイズ
		UIStatic();
		break;

	case enGameOverPhase::Delete:
		// オブジェクト削除（クリア時も同じ削除処理を使う）
		ObjectDelete();
		m_gameOverPhase = enGameOverPhase::OverMenu;
		break;

	case enGameOverPhase::OverMenu:
		// ゲームオーバーメニュー
		OverMenu();
		break;
	}
}

void Game::CameraJumpscare()
{
	
}


// 砂嵐演出
void Game::UIStatic()
{
	float deltaTime = g_gameTime->GetFrameDeltaTime();

	m_gameOverTimer += deltaTime;
	m_staticTimer += deltaTime;

	// 0.05秒ごとに画像を切り替え
	if (m_staticTimer >= 0.05f)
	{
		m_staticTimer -= 0.05f;

		m_staticIndex++;
		if (m_staticIndex >= 3)
		{
			m_staticIndex = 0;
		}
	}

	// 1秒かけて不透明へ
	m_staticAlpha = m_gameOverTimer;

	// 不透明になったら
	if (m_staticAlpha > 1.0f)
	{
		m_staticAlpha = 1.0f;
		m_gameOverPhase = enGameOverPhase::Delete;
	}

	m_staticSprite[m_staticIndex].SetMulColor(Vector4(1.0f, 1.0f, 1.0f, m_staticAlpha));
	m_staticSprite[m_staticIndex].Update();
}  


// オブジェクト削除
void Game::RemoveEnemy(EnemyBase* enemy)
{
	auto it = std::find(m_enemyBase.begin(), m_enemyBase.end(), enemy);
	if (it != m_enemyBase.end())
	{
		m_enemyBase.erase(it);
	}
}

void Game::RemoveAmmo(Ammo* ammo)
{
	auto it = std::find(m_ammos.begin(), m_ammos.end(), ammo);
	if (it != m_ammos.end())
	{
		m_ammos.erase(it);
	}
}

void Game::RemoveGroundItme(GroundItme* item)
{
	auto it = std::find(m_groundItmes.begin(), m_groundItmes.end(), item);
	if (it != m_groundItmes.end())
	{
		m_groundItmes.erase(it);
	}
}
void Game::ObjectDelete()
{
	if (m_seManager != nullptr)
	{
		m_seManager->StopAllSE();
	}
	m_BGM = nullptr;

	// 敵・ギミック
	for (auto enemyBase : m_enemyBase)
	{
		DeleteGO(enemyBase);
	}
	m_enemyBase.clear();

	for (auto door : m_doors)
	{
		DeleteGO(door);
	}
	m_doors.clear();

	for (auto sw : m_switchs)
	{
		DeleteGO(sw);
	}
	m_switchs.clear();

	DeleteGO(m_player);
	m_player = nullptr;

	// ポイントライト削除
	for (auto pt : m_pointLightList)
	{
		delete pt;
	}
	m_pointLightList.clear();

	// アイテム等を削除
	DeleteGO(m_itmeManager);
	m_itmeManager = nullptr;

	DeleteGO(m_itme);
	m_itme = nullptr;

	DeleteGO(m_revolverUI);
	m_revolverUI = nullptr;

	for (auto ammo : m_ammos)
	{
		DeleteGO(ammo);
	}
	m_ammos.clear();

	for (auto groundItem : m_groundItmes)
	{
		DeleteGO(groundItem);
	}
	m_groundItmes.clear();

	// ステージ関連を削除
	DeleteGO(m_stage);
	m_stage = nullptr;

	DeleteGO(m_mainCamera);
	m_mainCamera = nullptr;

	// 次の段階へ（ゲームオーバー演出用）
}  


// ゲームオーバーメニュー
void Game::OverMenu()
{
	m_selectFrame.SetScale(Vector3(1.0f, 1.0f, 1.0f));

	// 上
	if (g_pad[0]->IsTrigger(enButtonUp))
	{
		m_overMenuSelectedIndex--;
		if (m_overMenuSelectedIndex < 0)
		{
			m_overMenuSelectedIndex = 1;
		}
	}
	
	// 下
	if (g_pad[0]->IsTrigger(enButtonDown))
	{
		m_overMenuSelectedIndex++;
		if (m_overMenuSelectedIndex >= 2)
		{
			m_overMenuSelectedIndex = 0;
		}
	}

	// 選択枠の位置を更新
	m_selectFrame.SetPosition(m_menuPosition[m_overMenuSelectedIndex + 2]);

	// 決定入力
	if (g_pad[0]->IsTrigger(enButtonB))
	{
		switch (m_overMenuSelectedIndex)
		{
		case 0:
			// REWIND（再ロード）
			StartNewGameLoad();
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
	// クリア地点マーカー
	if (m_gameState == enGameState::InGame || m_gameState == enGameState::Menu)
	{
		//m_modelRender.Draw(rc);
	}

	if (m_gameState == enGameState::Title)
	{
		m_blackBoard.Draw(rc);
		m_startSprite.Draw(rc);
		if (m_showInstructionImage)
		{
			m_instructionSprite.Draw(rc);
		}

		m_selectFrame.Draw(rc);
	}

	if (m_gameState == enGameState::Loading)
	{
		m_blackBoard.Draw(rc);
		m_loadingFont.Draw(rc);
		m_loadingTipFont.Draw(rc);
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

	if (m_gameState == enGameState::Clear)
	{
		m_blackBoard.Draw(rc);
		if (m_isClearFadeDone)
		{
			m_clearMainFont.Draw(rc);
			m_clearBackFont.Draw(rc);
			m_selectFrame.Draw(rc);
		}
	}
}
