#pragma once
class MainCamera;
class Player;

/// <summary>
/// リボルバーの弾倉の状態eume
/// </summary>
enum class ChamberState
{
	Empty,  // 空の薬室
	Loaded, // 未発砲の弾が入ってる
	Fired   // 発砲済みの弾が入ってる
};


/// <summary>
/// /アイテムの制御クラス
/// </summary>

class Itme:public IGameObject
{
public:
	Itme()
	{
		m_modelRender.Init("Assets/modelData/PlayerItem/Revolver.tkm"); 
	}
	~Itme(){}

	bool Start();
	void Update();
	void ItmePosition(float, float, float);            // アイテムの座標計算
	void ItemRotation();            // アイテムの角度計算

	void EnjectCasing();            // リボルバーの薬莢を排出処理
	bool LoadBullet(int);           // リボルバーのリロード処理
	bool FireChamber(int);          // リボルバーの発砲処理
	void DamageRay();               // ダメージレイを飛ばす
	void Render(RenderContext& rc);

	MainCamera* m_mainCamera;
	Player* m_player;

	ModelRender m_modelRender;                   // モデルレンダー
	Vector3 m_position;                          // ローカルな座標
	Quaternion m_rotation;                       // ローカルな角度
	Vector3 m_scale = Vector3(0.1f,0.1f,0.1f);   // 大きさ

	Vector3 m_targetPosition;    // 目標座標
	Vector3 m_ItmePosition;      // アイテムの座標
	Quaternion m_yawRotation;    // 左右の角度
	Quaternion m_pitchRotation;  // 上下の角度
	
	float m_targetYaw;           // 左右の目標角度
	float m_targetPitch;         // 上下の目標角度
	float m_yaw;                 // 左右の角度数値
	float m_pitch;               // 上下の角度数値

	int m_currentChamber = 0;             // 現在装填している薬室
	int m_requirentChamber = 0;           // そうた
	int m_requiredButton = 0;             // ランダムな入力ボタン

	static const int MAX_AMMO = 6;        // 薬室の数
	
	ChamberState m_chambers[MAX_AMMO] = {
		ChamberState::Loaded,
		ChamberState::Loaded,
		ChamberState::Loaded,
		ChamberState::Loaded,
		ChamberState::Loaded,
		ChamberState::Loaded
	};
};

