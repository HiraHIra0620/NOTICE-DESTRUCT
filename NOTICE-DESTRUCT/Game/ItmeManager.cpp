#include "stdafx.h"
#include "ItmeManager.h"
#include "Itme.h"
#include "RevolverUI.h"
#include "time.h"
#include "MainCamera.h"
#include "GroundItme.h"
#include "Ammo.h"
#include "Zombie.h"
#include "Switch.h"
#include "SEManager.h"

bool ItmeManager::Start()
{
	//ポイントライトを作成する。
	/*PointLight* pointLight = new PointLight;
	pointLight->Init();
	m_pointLightList.push_back(pointLight);*/

	m_pointLight->Init();

	//ポイントライトのパラメータを設定する。
	//ポイントライトの色。
	m_pointLight->SetColor(Vector3(0.0f, 0.0f, 0.0f));
	//ポイントライトの影響範囲。
	m_pointLight->SetRange(4500.0f);
	//ポイントライトの減衰率。
	m_pointLight->SetAffectPowParam(0.8f);

	srand(time(nullptr));
	return true;
}

void  ItmeManager::Update()
{
	m_itme = FindGO<Itme>("itme");
	m_revolverUI = FindGO<RevolverUI>("revolverUI");
	m_mainCamera = FindGO<MainCamera>("mainCamera");

	PickUpItemes();

	// 残弾数の表示
	wchar_t ZText[60];
	swprintf_s(ZText, L"AMMO : %d", static_cast<int>(m_stockAmmo));
	m_fontRender.SetText(ZText);
	m_fontRender.SetScale({ 1.0f });
	m_fontRender.SetPosition({ -900.0f,-400.0f,0.0f });

	if (m_itme != nullptr) {
		Vector3 pointLightPosition = m_itme->m_position;
		pointLightPosition.z += 600.0f;

		/*for (auto pt : m_pointLightList) {
			pt->SetPosition(pointLightPosition);
			pt->Update();
		}*/
		m_pointLight->SetPosition(pointLightPosition);
		m_pointLight->Update();
	}

	// 今何を持っているのか
	switch (m_itmeState)
	{
	case ItmeState::Revilver:
		RevolverMove();
		break;

	case ItmeState::Map:
		MapMove();
		break;

	default:
		// 何も持っていない。
		break;
	}
}


void ItmeManager::PickUpItemes()
{
	// カメラの前方方向にレイを飛ばす。

	Vector3 rayStart = g_camera3D->GetPosition();
	Vector3 forward = g_camera3D->GetForward();
	Vector3 rayEnd = rayStart + forward * m_pickupDistance;
	Vector3 hitPos;

	const btCollisionObject* hitObject = nullptr;

	//Ray判定
	if (!PhysicsWorld::GetInstance()->RayTest(
		rayStart, rayEnd, hitPos, hitObject))
	{
		return;
	}
	
	// 個別の番号を取得
	GroundItme* groundItme =
		static_cast<GroundItme*>(hitObject->getUserPointer());

	Ammo* ammo =
		static_cast<Ammo*>(hitObject->getUserPointer());
	
	Switch* sw =
		static_cast<Switch*>(hitObject->getUserPointer());

	// アイテムの種類を判定
	int itemType = hitObject->getUserIndex();

	if (!g_pad[0]->IsTrigger(enButtonA))
	{
		return;
	}

	// 銃とマップなら
	if (itemType == 2)
	{
		// マップと銃を拾う
		// 削除する
		PickUpRevolverAndMap();
		groundItme->PickUp();
	}
	// 弾薬箱なら
	else if (itemType == 3)
	{
		//残り弾数を増やす
		// 削除する
		PickUpAmmoBox();
		ammo->PickUp();
	}
	else if (itemType == 4)
	{
		// ドアを起動する
		sw->ProcessTransitionPushIdleState();
	}
}


void ItmeManager::PickUpRevolverAndMap()
{
	if (m_hasRevolverAndMap)
	{
		return;
	}

	m_hasRevolverAndMap = true;
	

	// 手持ち用リボルバーを生成
	m_itme = NewGO<Itme>(0, "itme");
	m_revolverUI = NewGO<RevolverUI>(0, "revolverUI");

	// 銃とマップを取得した状態にする
	m_itmeState = ItmeState::Revilver;
}


void ItmeManager::PickUpAmmoBox()
{
	// アイテムを削除

	
	// 予備弾薬を6発増やす
	m_stockAmmo += 6;
}


/// <summary>
/// マップの動き
/// </summary>
void ItmeManager::MapMove()
{
	m_itme->ItmePosition(0.0f, 5.0f, 30.0f);
}

/// <summary>
/// リボルバーの動き
/// </summary>
void ItmeManager::RevolverMove()
{
	switch (m_revolverState)
	{
	// シリンダーが閉じているとき
	case RevolverState::None:

		//エイム時
		if (g_pad[0]->IsPress(enButtonLB2))
		{
			m_mainCamera->m_moveSpeed = 1.0f;
			m_itme->ItmePosition(0.0f, 5.0f, 30.0f);
			m_mainCamera->SetAngle(0.5f);
		}
		// 非エイム時
		else
		{
			m_mainCamera->m_moveSpeed = 2.5f;
			m_itme->ItmePosition(20.0f, 15.0f, 60.0f);
			m_mainCamera->SetAngle(1.0f);
		}

		// RB2ボタンが押された場合
		if (g_pad[0]->IsTrigger(enButtonRB2))
		{
			// 弾が入ってる場合
			// 発砲時光らせる。
			// 発砲音を出す。
			if (m_itme->m_chambers[m_itme->m_currentChamber] == ChamberState::Loaded) 
			{
				m_mainCamera->StartCameraShake(0.2f, 8.0f);
				m_pointLight->SetColor(Vector3(0.5f, 0.1f, 0.0f));

				m_seManager = FindGO<SEManager>("seManager");
				m_seManager->PlaySE(4,m_itme->m_ItmePosition);
			}
		
			// 弾を撃つ。（ダメージレイ）
			m_itme->FireChamber(m_itme->m_currentChamber);
		}
		// そうじゃない場合
		else
		{
			// 光らせない
			m_pointLight->SetColor(Vector3(0.0f, 0.0f, 0.0f));
		}

		// Lボタンでシリンダーを開く
		if (g_pad[0]->IsTrigger(enButtonLB1))
		{
			m_seManager = FindGO<SEManager>("seManager");
			m_seManager->PlaySE(8, m_itme->m_ItmePosition);

			m_revolverUI->SetUIOpen(true);
			m_revolverState = RevolverState::Load;
		}

		break;

	// シリンダーを開いているとき
	case RevolverState::Load:
		m_itme->ItmePosition(20.0f, 15.0f, 60.0f);
		
		// Rボタンで薬莢を排出
		if (g_pad[0]->IsTrigger(enButtonRB1))
		{
			m_revolverState = RevolverState::Eject;
		}
		// Lボタンでシリンダーを閉じる
		if (g_pad[0]->IsTrigger(enButtonLB1))
		{
			m_seManager = FindGO<SEManager>("seManager");
			m_seManager->PlaySE(8, m_itme->m_ItmePosition);

			m_revolverUI->SetUIOpen(false);
			m_revolverState = RevolverState::None;
		}
		
		CommandSelection();
		break;

	//薬莢排出時
	case RevolverState::Eject:
		m_itme->ItmePosition(20.0f, 15.0f, 60.0f);

		m_seManager = FindGO<SEManager>("seManager");
		m_seManager->PlaySE(6, m_itme->m_ItmePosition);

		m_itme->EnjectCasing();

		m_revolverState = RevolverState::Load;
		break;
	}
	m_revolverUI->CommandCollar(m_selectCommand);
	CheckReloadAvailadle();
	m_itme->ItemRotation();
}

void ItmeManager::CheckReloadAvailadle()
{
	m_hasEmptyChamber = false;

	int MAX_AMMO = m_itme->MAX_AMMO;

	for (int i = 0;i < MAX_AMMO;i++)
	{
		if (m_itme->m_chambers[i] == ChamberState::Empty)
		{
			m_hasEmptyChamber = true;

			break;
		}
	}
}


void ItmeManager::CommandSelection()
{
	if (!m_hasEmptyChamber)
	{
		m_selectCommand = -1;
		return;
	}

	if (m_stockAmmo <= 0)
	{
		m_selectCommand == -1;
		return;
	}

	if (m_selectCommand == -1)
	{
		m_selectCommand = rand() % 4;
		return;
	}

	// 押されたボタンを調べる
	int command = -1;
	
	if (g_pad[0]->IsTrigger(enButtonA))
	{
		command = 0;
	}
	if (g_pad[0]->IsTrigger(enButtonB))
	{
		command = 1;
	}
	if (g_pad[0]->IsTrigger(enButtonX))
	{
		command = 2;
	}
	if (g_pad[0]->IsTrigger(enButtonY))
	{
		command = 3;
	}

	if (command == -1)
	{
		return;
	}

	//押されたボタンがあっていればリロード
	if (m_selectCommand == command)
	{
		int MAX_AMMO = m_itme->MAX_AMMO;

		for (int i = 0;i < MAX_AMMO;i++)

		{
			if (m_itme->m_chambers[i] == ChamberState::Empty)
			{
				// 装填に成功した場合だけ弾数を減らす
				if (m_itme->LoadBullet(i))
				{
					m_seManager->PlaySE(7, m_itme->m_ItmePosition);

					m_stockAmmo--;

					m_selectCommand = rand() % 4;
				}
				break;
			}
		}
	}
}

void ItmeManager::Render(RenderContext& rc)
{
	m_fontRender.Draw(rc);
}