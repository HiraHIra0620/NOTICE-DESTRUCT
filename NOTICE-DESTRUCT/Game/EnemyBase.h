#pragma once
#include "AI/PathFinding/NaviMesh.h"
#include "AI/PathFinding/Path.h"
#include "AI/PathFinding/PathFinding.h"

/// <summary>
/// 敵の共通機能
/// </summary>

class SEManager;
class Player;

class EnemyBase:public IGameObject
{
public:

	virtual ~EnemyBase(){}

	bool Start() override;
	virtual void Update();
	void Render(RenderContext& rc);

	// 共通の更新処理
	void UpdateCommon();

	virtual void SetPosition(const Vector3& position)
	{
		m_position = position;
	}

	// 死亡判定
	bool IsDead() const
	{
		return m_isDead;
	}

	// 視界設定を変更
	void SetVision(
		float distance,
		float angle,
		float eyeHeight
	)
	{
		m_viewDistance = distance;
		m_viewAngle = angle;
		m_eyeHeight = eyeHeight;
	}

	// 視界を有効・無効にする
	void SetUseVision(bool useVision)
	{
		m_useVision = useVision;
	}

	// 発見状態を取得
	bool IsPlayerDetected() const
	{
		return m_canSeePlayer;
	}

	// 追跡期間の設定変更
	void SetLostSightTime(float time)
	{
		m_lostSightLimit = time;
	}

	// ナビメッシュを取得
	void SetNaviMesh(const nsAI::NaviMesh* naviMesh)
	{
		m_naviMesh = naviMesh;
	}
	
	enum EnAnimationClip {
		enAnimationClip_idle,	// 待機アニメーション。
		enAnimationClip_Run,    // 走るアニメーション
		enAnimationClip_Dying,  // 死亡アニメーション
		enAnimationClip_Num,	// アニメーションクリップの数。
	};

	virtual const char* GetModelFilePath() = 0; // モデルのファイルパスを渡す
	virtual const char* GetAnimationFilePath(EnAnimationClip fileNumber) = 0; // アニメーションのファイルパスを渡す
	virtual AnimationClip* GetAnimationClip() = 0; // アニメーションクリップのパスを渡す
	virtual const int* GetEnAnimation() = 0;   // アニメーションクリップ数のパスを渡す

	virtual void TakeDamage(int); // ダメージ処理

	void Attack(); // 攻撃処理
	virtual void OnDead() = 0; // 死んだときの処理
	virtual bool OnStart() = 0;// 個別の初期化
	
	SEManager* m_seManager = nullptr;               // 息遣い。
	SoundSource* m_breathSE = nullptr;

	AnimationClip m_animClips[enAnimationClip_Num];	//アニメーションクリップ。
	ModelRender m_modelRender;                      // モデルレンダー
	PhysicsGhostObject m_physicsGhostObject;        // ゴーストオブジェクト。
	Quaternion m_rotation;
	Vector3 m_position;
	Vector3 m_scale = Vector3::One;

protected:
	
	Player* m_player = nullptr;                              // プレイヤー参照キャッシュ(FindGO頻度削減)
	float m_visionCheckTimer = 0.0f;                         // 視認判定の間引き用

	// 視界関連
	float m_viewDistance = 1500.0f;                          // 視認距離
	float m_viewAngle = 100.0f;                              // 視野角
	float m_eyeHeight = 100.0f;                              // 目の高さ
	bool m_useVision = true;                                 // 視界有効なのをONでOF
	bool m_canSeePlayer = false;                             // プレイヤーを発見しているか
	bool CanSeePlayer();                                     // 視界処理
	bool IsPlayerInViewRange(const Vector3& playerPosition); // 視野角・距離の判定
	
	// 追跡関連
	bool m_isChasing = false;                                // 追跡状態
	float m_lostSightTimer = 0.0f;                           // 見失ってからの経過時間
	float m_lostSightLimit = 3.0f;                           // 見失ってからの追跡を維持する時間
	Vector3 m_lastKnowPosition;                              // 最後に見たプレイヤーの位置
	void UpdateChase();                                      // 追跡管理

	// ジャンプスケア関連
	bool m_isJumscareStarted = false;                        // 開始しているか
	void StartJumpscare();                                   // ジャンプスケアの開始処理

	// ステータス関連
	int m_hp = 1;                                            // 体力
	bool m_isDead = false;                                   // 死亡してるか
	bool m_isDeathAnimationFinished = false;                 // 死亡アニメーション再生されてるか。
	bool IsInScreen() const;                                 // 画面外か

	// 経路探索・移動関連
	const nsAI::NaviMesh* m_naviMesh = nullptr;
	nsAI::Path m_path;                // 移動経路
	nsAI::PathFinding m_pathFinding;  // 経路探索の器
	Vector3 m_lastPathTargetPosition; // 前回の目標位置
	bool m_isPathCreated = false;     // 経路が作成済みかどうか
	float m_pathUpdateTimer = 0.0f;   // 経路再探索の間引き用
	// 経路関連
	void UpdatePath();
	// 指定ターゲットへの経路更新（徘徊でも使用）
	bool UpdatePathToTarget(const Vector3& target, bool forceRepath = false, float repathDistance = 150.0f, float repathInterval = 0.25f);
	void MoveAlongPath(float moveSpeed);
	void ClearPath() { m_isPathCreated = false; }
};
