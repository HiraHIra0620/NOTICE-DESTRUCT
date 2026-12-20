#pragma once

#include "Level3DRender/LevelRender.h"

class Player;
class MainCamera;
class Itme;
class ItmeManager;
class RevolverUI;
class Stage;
class GroundItme;
class EnemyBase;
class Ammo;
class Door;
class Switch;
class SEManager;

/// <summary>
/// ゲームの進行状態
/// </summary>
enum class enGameState
{
	Title,    // タイトル
	Loading,  // ロード中
	InGame,   // ゲーム中
	Menu,     // メニュー中
	Clear,    // ゲームクリア
	GameOver  // ゲームオーバー
};

/// <summary>
/// ゲームオーバーの段階管理
/// </summary>
enum class enGameOverPhase
{
	Jumpscare,  // ジャンプスケア
	Static,     // 砂嵐演出
	Delete,     // オブジェクト削除
	OverMenu    // ゲームオーバーメニュー
};

class Game : public IGameObject
{
public:
	Game() {}
	~Game() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

	void UpdateTitle();    // タイトル中の処理 
	void StartLoading();   // ロード開始
	void UpdateLoading();  // ロード画面更新/分割ロード実行
	void InStartGame();    // ゲーム開始時の初期化(互換用)
	void UpdateInGame();   // ゲーム中の処理
	void InMenu();         // メニュー中
	bool CheckClear();     // クリア判定
	void UpdateClear();    // クリア処理
	void UpdateGameOver(); // ゲームオーバー処理

	void CameraJumpscare();// ジャンプスケア
	void UIStatic();   // 砂嵐演出
	void ObjectDelete();   // オブジェクト削除
	void OverMenu(); // ゲームオーバーメニュー

	void ChangeGameState(enGameState newState) // ステートを切り替える
	{
		m_gameState = newState;
	}

	void RemoveEnemy(EnemyBase* enemy);
	void RemoveAmmo(Ammo* ammo);
	void RemoveGroundItme(GroundItme* item);

	Player* m_player = nullptr;
	MainCamera* m_mainCamera = nullptr;
	Itme* m_itme = nullptr;
	ItmeManager* m_itmeManager = nullptr;
	RevolverUI* m_revolverUI = nullptr;
	Stage* m_stage = nullptr;
	SEManager* m_seManager = nullptr;

	std::vector<Ammo*> m_ammos;
	std::vector<GroundItme*> m_groundItmes;

	SoundSource* m_BGM = nullptr;

	LevelRender m_levelRender;				//レベルレンダー。

	std::vector<Switch*> m_switchs;                 // ドア用スイッチ
	std::vector<Door*> m_doors;                     // ドア
	std::vector<EnemyBase*> m_enemyBase;
	std::vector<PointLight*> m_pointLightList;			// ポイントライト。

private:
	// ロードを何段階かに分けて、遷移時のフリーズを減らす
	enum enLoadStep
	{
		enLoadStep_CreateCore = 0, // カメラ/ステージ等
		enLoadStep_Level,          // レベル構築(重い)
		enLoadStep_LightAndSound,  // ライト/BGM等
		enLoadStep_Done
	};

	void StartNewGameLoad();
	void ExecuteLoadStep();

	enGameState m_gameState = enGameState::Title;
	enGameOverPhase m_gameOverPhase = enGameOverPhase::Jumpscare;

	Vector3 m_position;
	Quaternion m_rotation;
	ModelRender m_modelRender;

	// タイトル用
	SpriteRender m_startSprite; //メニュー枠
	SpriteRender m_instructionSprite; // タイトルの操作説明画像
	bool m_showInstructionImage = false; // 操作説明画像の表示状態

	// UI砂嵐
	SpriteRender m_staticSprite[3]; //砂嵐

	// ゲームオーバーメニュー
	SpriteRender m_overMenuSprite; // メニュー枠
	SpriteRender m_blackBoard;     // 背景黒

	SpriteRender m_selectFrame;    // 選択枠

	FontRender m_loadingFont;
	FontRender m_loadingTipFont;
	FontRender m_clearMainFont;
	FontRender m_clearBackFont;

	// クリア地点
	Vector3 m_clearPosition = Vector3(-3000.0f, 0.0f, 2000.0f); //座標
	bool m_hasClearPoint = false; // レベル側にClearPointがあるか
	int m_clearTransitionDelayFrames = 0; // クリア遷移時の遅延フレーム
	float m_clearFadeTimer = 0.0f; // クリア時の暗転タイマー
	bool m_isClearFadeDone = false; // clear fade finished
	int m_clearSelectedIndex = 0;   // clear menu selection

	// 選択番号との枠の座標
	Vector3 m_menuPosition[4] =
	{
		// タイトル用
		Vector3(-560.0f, 90.0f, 0.0f), // START VIEWING
		Vector3(-560.0f, -160.0f, 0.0f), // INSTRUCTIONS FOR USE

		// ゲームオーバ用
		Vector3(-825.0f,135.0f, 0.0f), // REWIND
		Vector3(-825.0f,65.0f, 0.0f)  // EXIT
	};

	
	float m_clearDistance = 500.0f;  // クリアから距離

	// ゲームオーバーメニューの選択管理
	int m_titleSelectedIndex = 0;       // タイトル

	int m_overMenuSelectedIndex = 0;    // オーバー

	float m_gameOverTimer = 0.0f;

	float m_staticTimer = 0.0f;
	float m_staticAlpha = 0.0f;

	int m_staticIndex = 0;

	float m_jumpscareTimer = 0.0f;

	bool m_isJumpscareActive = false;

	// ロード関連
	int m_loadStep = enLoadStep_CreateCore;
	float m_loadingDotTimer = 0.0f;
	int m_loadingDotCount = 0;
	bool m_waitOneFrameForLoadingDraw = false;
};
