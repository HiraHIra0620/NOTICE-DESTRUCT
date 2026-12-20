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
	//繝昴う繝ｳ繝医Λ繧､繝医ｒ菴懈・縺吶ｋ縲・
	/*PointLight* pointLight = new PointLight;
	pointLight->Init();
	m_pointLightList.push_back(pointLight);*/

	m_pointLight->Init();

	//繝昴う繝ｳ繝医Λ繧､繝医・繝代Λ繝｡繝ｼ繧ｿ繧定ｨｭ螳壹☆繧九・
	//繝昴う繝ｳ繝医Λ繧､繝医・濶ｲ縲・
	m_pointLight->SetColor(Vector3(0.0f, 0.0f, 0.0f));
	//繝昴う繝ｳ繝医Λ繧､繝医・蠖ｱ髻ｿ遽・峇縲・
	m_pointLight->SetRange(4500.0f);
	//繝昴う繝ｳ繝医Λ繧､繝医・貂幄｡ｰ邇・・
	m_pointLight->SetAffectPowParam(0.8f);

	m_seManager = FindGO<SEManager>("seManager");

	srand(time(nullptr));

	// 操作表示フォント（白・画面中央より左）
	m_interactFont.SetPosition(-520.0f, 0.0f, 0.0f);
	m_interactFont.SetScale(0.9f);
	m_interactFont.SetColor(1.0f, 1.0f, 1.0f, 1.0f);
	m_interactFont.SetText(L"");
	return true;
}

void  ItmeManager::Update()
{
	m_itme = FindGO<Itme>("itme");
	m_revolverUI = FindGO<RevolverUI>("revolverUI");
	m_mainCamera = FindGO<MainCamera>("mainCamera");

	// レイが届いた対象の操作表示を更新
	UpdateInteractPrompt();

	PickUpItemes();

	// 谿句ｼｾ謨ｰ縺ｮ陦ｨ遉ｺ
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
	// アイテム未所持/削除済みなら操作しない
	if (m_itme == nullptr || m_mainCamera == nullptr)
	{
		return;
	}


	// 莉贋ｽ輔ｒ謖√▲縺ｦ縺・ｋ縺ｮ縺・
	switch (m_itmeState)
	{
	case ItmeState::Revilver:
		RevolverMove();
		break;

	case ItmeState::Map:
		MapMove();
		break;

	default:
		// 菴輔ｂ謖√▲縺ｦ縺・↑縺・・
		break;
	}
}


void ItmeManager::UpdateInteractPrompt()
{
	m_hasInteractTarget = false;
	if (g_camera3D == nullptr)
	{
		m_interactFont.SetText(L"");
		return;
	}

	Vector3 rayStart = g_camera3D->GetPosition();
	Vector3 rayEnd = rayStart + g_camera3D->GetForward() * m_pickupDistance;
	Vector3 hitPos;
	const btCollisionObject* hitObject = nullptr;

	if (!PhysicsWorld::GetInstance()->RayTest(
		rayStart, rayEnd, hitPos, hitObject))
	{
		m_interactFont.SetText(L"");
		return;
	}

	if (hitObject == nullptr)
	{
		m_interactFont.SetText(L"");
		return;
	}

	int itemType = hitObject->getUserIndex();
	if (itemType == 2 || itemType == 3)
	{
		m_interactFont.SetText(L"アイテムを取る");
		m_hasInteractTarget = true;
	}
	else if (itemType == 4)
	{
		m_interactFont.SetText(L"端末を起動する");
		m_hasInteractTarget = true;
	}
	else
	{
		m_interactFont.SetText(L"");
	}
}


void ItmeManager::PickUpItemes()
{
	// 繧ｫ繝｡繝ｩ縺ｮ蜑肴婿譁ｹ蜷代↓繝ｬ繧､繧帝｣帙・縺吶・

	Vector3 rayStart = g_camera3D->GetPosition();
	Vector3 forward = g_camera3D->GetForward();
	Vector3 rayEnd = rayStart + forward * m_pickupDistance;
	Vector3 hitPos;

	const btCollisionObject* hitObject = nullptr;

	//Ray蛻､螳・
	if (!PhysicsWorld::GetInstance()->RayTest(
		rayStart, rayEnd, hitPos, hitObject))
	{
		return;
	}
	
	// 蛟句挨縺ｮ逡ｪ蜿ｷ繧貞叙蠕・
	if (hitObject == nullptr)
	{
		return;
	}

	GroundItme* groundItme =
		static_cast<GroundItme*>(hitObject->getUserPointer());

	Ammo* ammo =
		static_cast<Ammo*>(hitObject->getUserPointer());
	
	Switch* sw =
		static_cast<Switch*>(hitObject->getUserPointer());

	// 繧｢繧､繝・Β縺ｮ遞ｮ鬘槭ｒ蛻､螳・
	int itemType = hitObject->getUserIndex();

	if (!g_pad[0]->IsTrigger(enButtonA))
	{
		return;
	}

	// 驫・→繝槭ャ繝励↑繧・
	if (itemType == 2)
	{
		// 繝槭ャ繝励→驫・ｒ諡ｾ縺・
		// 蜑企勁縺吶ｋ
		PickUpRevolverAndMap();
		groundItme->PickUp();
	}
	// 蠑ｾ阮ｬ邂ｱ縺ｪ繧・
	else if (itemType == 3)
	{
		//谿九ｊ蠑ｾ謨ｰ繧貞｢励ｄ縺・
		// 蜑企勁縺吶ｋ
		PickUpAmmoBox();
		ammo->PickUp();
	}
	else if (itemType == 4)
	{
		// 繝峨い繧定ｵｷ蜍輔☆繧・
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
	

	// 謇区戟縺｡逕ｨ繝ｪ繝懊Ν繝舌・繧堤函謌・
	m_itme = NewGO<Itme>(0, "itme");
	m_revolverUI = NewGO<RevolverUI>(0, "revolverUI");

	// 驫・→繝槭ャ繝励ｒ蜿門ｾ励＠縺溽憾諷九↓縺吶ｋ
	m_itmeState = ItmeState::Revilver;
}


void ItmeManager::PickUpAmmoBox()
{
	// 繧｢繧､繝・Β繧貞炎髯､

	
	// 莠亥ｙ蠑ｾ阮ｬ繧・逋ｺ蠅励ｄ縺・
	m_stockAmmo += 6;
}


/// <summary>
/// 繝槭ャ繝励・蜍輔″
/// </summary>
void ItmeManager::MapMove()
{
	m_itme->ItmePosition(0.0f, 5.0f, 30.0f);
}

/// <summary>
/// 繝ｪ繝懊Ν繝舌・縺ｮ蜍輔″
/// </summary>
void ItmeManager::RevolverMove()
{
	// RB2ボタン状態を毎フレーム更新（エッジ検出用）
	const bool firePressedNow = g_pad[0]->IsPress(enButtonRB2);
	const bool fireJustPressedNow = firePressedNow && !m_fireButtonWasPressed;
	m_fireButtonWasPressed = firePressedNow;

	// 発砲クールダウン更新（連射防止）
	const float dt = g_gameTime->GetFrameDeltaTime();
	if (m_fireCooldownTimer > 0.0f)
	{
		m_fireCooldownTimer -= dt;
		if (m_fireCooldownTimer < 0.0f)
		{
			m_fireCooldownTimer = 0.0f;
		}
	}


	switch (m_revolverState)
	{
	// 繧ｷ繝ｪ繝ｳ繝繝ｼ縺碁哩縺倥※縺・ｋ縺ｨ縺・
	case RevolverState::None:
	{

		//繧ｨ繧､繝譎・
		if (g_pad[0]->IsPress(enButtonLB2))
		{
			m_mainCamera->m_moveSpeed = 1.0f;
			m_itme->ItmePosition(0.0f, 5.0f, 30.0f);
			m_mainCamera->SetAngle(0.5f);
		}
		// 髱槭お繧､繝譎・
		else
		{
			m_mainCamera->m_moveSpeed = 2.5f;
			m_itme->ItmePosition(20.0f, 15.0f, 60.0f);
			m_mainCamera->SetAngle(1.0f);
		}

		// RB2繝懊ち繝ｳ縺梧款縺輔ｌ縺溷ｴ蜷・
		// RB2: 押した瞬間のみ発砲（押しっぱなし連射防止）+ クールダウン
		const bool canFireNow = fireJustPressedNow && (m_fireCooldownTimer <= 0.0f);
		if (canFireNow)
		{
			// Loaded chamber
			if (m_itme->m_chambers[m_itme->m_currentChamber] == ChamberState::Loaded) 
			{
				m_mainCamera->StartCameraShake(0.2f, 8.0f);
				m_pointLight->SetColor(Vector3(0.5f, 0.1f, 0.0f));
				m_seManager->PlaySE(4, m_itme->m_ItmePosition, 2000.0f, 6.5f);
			}
			else
			{
				m_pointLight->SetColor(Vector3(0.0f, 0.0f, 0.0f));
			}

			// Fire (even dry-fire gets cooldown)
			m_itme->FireChamber(m_itme->m_currentChamber);
			m_fireCooldownTimer = m_fireInterval;
		}
		else if (!firePressedNow)
		{
			// トリガーを離している時だけ消灯（押しっぱなし中の再発火を防ぐ）
			m_pointLight->SetColor(Vector3(0.0f, 0.0f, 0.0f));
		}
		// 縺昴≧縺倥ｃ縺ｪ縺・ｴ蜷・
		else
		{
			// 蜈峨ｉ縺帙↑縺・
			m_pointLight->SetColor(Vector3(0.0f, 0.0f, 0.0f));
		}

		// L繝懊ち繝ｳ縺ｧ繧ｷ繝ｪ繝ｳ繝繝ｼ繧帝幕縺・
		if (g_pad[0]->IsTrigger(enButtonLB1))
		{
			//m_seManager = FindGO<SEManager>("seManager");
			m_seManager->PlaySE(8, m_itme->m_ItmePosition);

			m_revolverUI->SetUIOpen(true);
			m_revolverState = RevolverState::Load;
		}

		break;
	}

	// 繧ｷ繝ｪ繝ｳ繝繝ｼ繧帝幕縺・※縺・ｋ縺ｨ縺・
	case RevolverState::Load:
		m_itme->ItmePosition(20.0f, 15.0f, 60.0f);
		
		// R繝懊ち繝ｳ縺ｧ阮ｬ闔｢繧呈賜蜃ｺ
		if (g_pad[0]->IsTrigger(enButtonRB1))
		{
			m_revolverState = RevolverState::Eject;
		}
		// L繝懊ち繝ｳ縺ｧ繧ｷ繝ｪ繝ｳ繝繝ｼ繧帝哩縺倥ｋ
		if (g_pad[0]->IsTrigger(enButtonLB1))
		{
			//m_seManager = FindGO<SEManager>("seManager");
			m_seManager->PlaySE(8, m_itme->m_ItmePosition);

			m_revolverUI->SetUIOpen(false);
			m_revolverState = RevolverState::None;
		}
		
		CommandSelection();
		break;

	//阮ｬ闔｢謗貞・譎・
	case RevolverState::Eject:
		m_itme->ItmePosition(20.0f, 15.0f, 60.0f);

		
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

	// 謚ｼ縺輔ｌ縺溘・繧ｿ繝ｳ繧定ｪｿ縺ｹ繧・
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

	//謚ｼ縺輔ｌ縺溘・繧ｿ繝ｳ縺後≠縺｣縺ｦ縺・ｌ縺ｰ繝ｪ繝ｭ繝ｼ繝・
	if (m_selectCommand == command)
	{
		int MAX_AMMO = m_itme->MAX_AMMO;

		for (int i = 0;i < MAX_AMMO;i++)

		{
			if (m_itme->m_chambers[i] == ChamberState::Empty)
			{
				// 陬・｡ｫ縺ｫ謌仙粥縺励◆蝣ｴ蜷医□縺大ｼｾ謨ｰ繧呈ｸ帙ｉ縺・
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

	if (m_hasInteractTarget)
	{
		m_interactFont.Draw(rc);
	}
}
