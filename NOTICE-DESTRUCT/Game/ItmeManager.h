#pragma once
class Itme;
class RevolverUI;
class MainCamera;
class SEManager;

/// <summary>
/// 現在手に持っているアイテム
/// </summary>
enum class ItmeState
{
	NoItme,
	Revilver,
	Map
};

/// <summary>
/// リボルバーの状態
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
	void PickUpItemes();        // 銃とマップを一度だけ拾う処理
	void PickUpRevolverAndMap();// リボルバーとマップを取得
	void PickUpAmmoBox();       // 弾薬箱を取得
	void MapMove();             // マップの動作処理
	void RevolverMove();        // リボルバーの動作処理
	void CheckReloadAvailadle();// 空の薬室があるか処理
	void CommandSelection();    // ランダムなボタンを選出する処理

	void Render(RenderContext& rc);

	Itme* m_itme;
	RevolverUI* m_revolverUI =nullptr;
	MainCamera* m_mainCamera = nullptr;
	SEManager* m_seManager = nullptr;

	PointLight* m_pointLight = new PointLight;

	ItmeState m_itmeState = ItmeState::NoItme;
	RevolverState m_revolverState = RevolverState::None;
	FontRender  m_fontRender;
	
	bool m_hasRevolverAndMap = false;      // リボルバーとマップを所持しているか
	int m_stockAmmo = 6;                  // 予備弾薬
	float m_pickupDistance = 2000.0f;       // アイテムを拾える距離
	int m_selectCommand;                   // ボタン選択。 -1 = 選択なし、0 = A、1 = B、2 = X、3 = Y
	bool m_hasEmptyChamber = false;        // 空の薬室があるか
};

