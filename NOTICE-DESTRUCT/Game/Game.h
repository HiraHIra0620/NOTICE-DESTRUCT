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
	Title,   // タイトル
	InGame,  // ゲーム中
	Menu,    // メニュー画面
	Clear,   // ゲームクリア
	GameOver // ゲームオーバー
};

/// <summary>
/// ゲームオーバーの段階処理
/// </summary>
enum class enGameOverPhase
{
	Jumpscare,  // ジャンプスケア
	Static,     // 砂嵐演出
	Delete,     // オブジェクト削除
	OverMenu        // ゲームオーバー画面
};

class Game : public IGameObject
{
public:
	Game() {}
	~Game() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

	void UpdateTitle();    // タイトル時の処理 
	void InStartGame();    // ゲーム開始時の処理
	void UpdateInGame();   // ゲーム中の処理
	void InMenu();         // メニュー処理
	bool CheckClear();     // クリア判定
	void UpdateClear();    // クリア処理
	void UpdateGameOver(); // ゲームオーバー処理

	void CameraJumpscare();// ジャンプスケア
	void UIStatic();   // 砂嵐演出
	void ObjectDelete();   // オブジェクト削除
	void OverMenu(); // ゲームオーバー画面

	void ChangeGameState(enGameState newState) // ステートを切り替える
	{
		m_gameState = newState;
	}

	Player* m_player = nullptr;
	MainCamera* m_mainCamera = nullptr;
	Itme* m_itme = nullptr;
	ItmeManager* m_itmeManager = nullptr;
	RevolverUI* m_revolverUI = nullptr;
	Stage* m_stage = nullptr;
	SEManager* m_seManager = nullptr;

	Ammo* m_ammo[3] = { nullptr };
	GroundItme* m_groundItme = nullptr;

	SoundSource* m_BGM = nullptr;

	LevelRender m_levelRender;				//レベルレンダー。

	std::vector<Switch*> m_switchs;                 // ドア用スイッチ
	std::vector<Door*> m_doors;                     // ドア
	std::vector<EnemyBase*> m_enemyBase;
	std::vector<PointLight*> m_pointLightList;			// ポイントライト。

private:
	enGameState m_gameState = enGameState::Title;
	enGameOverPhase m_gameOverPhase = enGameOverPhase::Jumpscare;

	Vector3 m_position;
	Quaternion m_rotation;
	ModelRender m_modelRender;

	// タイトル画面
	SpriteRender m_startSprite; //メニュー表

	// UI演出
	SpriteRender m_staticSprite[3]; //砂嵐

	// ゲームオーバー画面
	SpriteRender m_overMenuSprite; // メニュー表
	SpriteRender m_blackBoard;     // 背景黒

	SpriteRender m_selectFrame;    // 選択枠

	// クリア地点
	Vector3 m_clearPosition = Vector3(-3000.0f, 0.0f, 2000.0f); //座標

	// 選択肢ごとの枠の座標
	Vector3 m_menuPosition[4] =
	{
		// タイトル用
		Vector3(-560.0f, 90.0f, 0.0f), // START VIEWING
		Vector3(-560.0f, -160.0f, 0.0f), // INSTRUCTIONS FOR USE

		// ゲームオーバ用
		Vector3(-825.0f,135.0f, 0.0f), // REWIND
		Vector3(-825.0f,65.0f, 0.0f)  // EXIT
	};

	
	float m_clearDistance = 500.0f;  // クリア判定距離

	// ゲームオーバーメニューの選択管理
	int m_titleSelectedIndex = 0;       // タイトル

	int m_overMenuSelectedIndex = 0;    // オーバー

	float m_gameOverTimer = 0.0f;

	float m_staticTimer = 0.0f;
	float m_staticAlpha = 0.0f;

	int m_staticIndex = 0;

	float m_jumpscareTimer = 0.0f;

	bool m_isJumpscareActive = false;
};