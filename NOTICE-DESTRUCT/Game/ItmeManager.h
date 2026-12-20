#pragma once
class Itme;
class RevolverUI;
class MainCamera;
class SEManager;

/// <summary>
/// 迴ｾ蝨ｨ謇九↓謖√▲縺ｦ縺・ｋ繧｢繧､繝・Β
/// </summary>
enum class ItmeState
{
	NoItme,
	Revilver,
	Map
};

/// <summary>
/// 繝ｪ繝懊Ν繝舌・縺ｮ迥ｶ諷・
/// </summary>
enum class RevolverState
{
	None,
	Eject,
	Load,
};

class ItmeManager :public IGameObject
{
public:

	ItmeManager() {}
	~ItmeManager(){}

	bool Start();
	void Update();
	void PickUpItemes();        // 驫・→繝槭ャ繝励ｒ荳蠎ｦ縺縺第鏡縺・・逅・
	void UpdateInteractPrompt();      // レイ範囲内の操作表示を更新する
	void PickUpRevolverAndMap();// 繝ｪ繝懊Ν繝舌・縺ｨ繝槭ャ繝励ｒ蜿門ｾ・
	void PickUpAmmoBox();       // 蠑ｾ阮ｬ邂ｱ繧貞叙蠕・
	void MapMove();             // 繝槭ャ繝励・蜍穂ｽ懷・逅・
	void RevolverMove();        // 繝ｪ繝懊Ν繝舌・縺ｮ蜍穂ｽ懷・逅・
	void CheckReloadAvailadle();// 遨ｺ縺ｮ阮ｬ螳､縺後≠繧九°蜃ｦ逅・
	void CommandSelection();    // 繝ｩ繝ｳ繝繝縺ｪ繝懊ち繝ｳ繧帝∈蜃ｺ縺吶ｋ蜃ｦ逅・

	void Render(RenderContext& rc);

	Itme* m_itme;
	RevolverUI* m_revolverUI =nullptr;
	MainCamera* m_mainCamera = nullptr;
	SEManager* m_seManager = nullptr;

	PointLight* m_pointLight = new PointLight;

	ItmeState m_itmeState = ItmeState::NoItme;
	RevolverState m_revolverState = RevolverState::None;
	FontRender  m_fontRender;
	FontRender  m_interactFont;       // アイテム/端末の操作表示
	bool m_hasInteractTarget = false; // レイが操作対象に当たっているか
	
	bool m_hasRevolverAndMap = false;      // 繝ｪ繝懊Ν繝舌・縺ｨ繝槭ャ繝励ｒ謇謖√＠縺ｦ縺・ｋ縺・
	int m_stockAmmo = 6;                  // 莠亥ｙ蠑ｾ阮ｬ
	float m_pickupDistance = 450.0f;       // 繧｢繧､繝・Β繧呈鏡縺医ｋ霍晞屬
	int m_selectCommand;                   // 繝懊ち繝ｳ驕ｸ謚槭・-1 = 驕ｸ謚槭↑縺励・ = A縲・ = B縲・ = X縲・ = Y
	bool m_hasEmptyChamber = false;        // 遨ｺ縺ｮ阮ｬ螳､縺後≠繧九°
	float m_fireCooldownTimer = 0.0f;     // 発砲クールダウン残り時間
	float m_fireInterval = 0.45f;          // 発砲間隔（秒）
	bool m_fireButtonWasPressed = false;   // RB2 edge detection (controller trigger)
};

