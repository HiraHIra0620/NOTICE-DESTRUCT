#pragma once
class Itme;
class ItmeManager;

class RevolverUI:public IGameObject
{
public:
	RevolverUI()
	{
		m_belltRender0.Init("Assets/modelData/UI_Folder/Bllet.DDS", 500.0f, 680.0f);
		m_belltRender1.Init("Assets/modelData/UI_Folder/Bllet.DDS", 500.0f, 680.0f);
		m_belltRender2.Init("Assets/modelData/UI_Folder/Bllet.DDS", 500.0f, 680.0f);
		m_belltRender3.Init("Assets/modelData/UI_Folder/Bllet.DDS", 500.0f, 680.0f);
		m_belltRender4.Init("Assets/modelData/UI_Folder/Bllet.DDS", 500.0f, 680.0f);
		m_belltRender5.Init("Assets/modelData/UI_Folder/Bllet.DDS", 500.0f, 680.0f);



		m_cylinderRender.Init("Assets/modelData/UI_Folder/Cylinder.DDS", 500.0f, 690.0f);
		m_commandWaku.Init("Assets/modelData/UI_Folder/waku.DDS", 100.0f, 120.0f);;
		m_commandBaseRender.Init("Assets/modelData/UI_Folder/CommandBase.DDS", 500.0f, 690.0f);
		m_commandARender.Init("Assets/modelData/UI_Folder/CommandA.DDS", 500.0f, 500.0f);
		m_commandBRender.Init("Assets/modelData/UI_Folder/CommandB.DDS", 500.0f, 500.0f);
		m_commandXRender.Init("Assets/modelData/UI_Folder/CommandX.DDS", 500.0f, 500.0f);
		m_commandYRender.Init("Assets/modelData/UI_Folder/CommandY.DDS", 500.0f, 500.0f);
	}

	~RevolverUI(){}

	bool Start();
	void Update();
	void Render(RenderContext& rc);
	void SetUIOpen(bool);
	void Slide();
	void CommandCollar(int);
	void CylinderAndBlletMove();

	Itme* m_itme;
	ItmeManager* m_itmeManager;

	Vector3 m_position;
	Quaternion m_rotation;

	float m_cylinderAngle;          // シリンダー角度
	Vector3 m_cylinderCenter;       // シリンダーUIの中心 
	float m_bulletRadius = 85.0f;   // 弾UIを置く半径
	Quaternion m_wakuRot;           // 選択枠の回転
	float m_slideOffsetX = -1200.0f;    // スライド位置
	float m_slideTargetX = -1200.0f;    // スライド目的位置
	float m_showOffsetX = -200.0f;     // 表示時の目標位置
	float m_hideOffsetX = -1200.0f;   // 非表示時の目標位置
	float m_slideSpeed = 0.1f;      // スライド速度
	bool m_isUIOpen = false;        // UIを表示するかどうか

	SpriteRender m_belltRender0;       // 装填された弾のUI
	SpriteRender m_belltRender1;       // 装填された弾のUI
	SpriteRender m_belltRender2;       // 装填された弾のUI
	SpriteRender m_belltRender3;       // 装填された弾のUI
	SpriteRender m_belltRender4;       // 装填された弾のUI
	SpriteRender m_belltRender5;       // 装填された弾のUI
	SpriteRender m_cylinderRender;    // シリンダーのUI
	SpriteRender m_commandBaseRender; // コマンド入力の枠UI
	SpriteRender m_commandWaku;       // 選択コマンドの枠UI
	SpriteRender m_commandARender;    // コマンドAのUI
	SpriteRender m_commandBRender;    // コマンドBのUI
	SpriteRender m_commandXRender;    // コマンドXのUI
	SpriteRender m_commandYRender;    // コマンドYのUI

	SpriteRender* m_bulletRenders[6] = { //薬室の数だけ
		&m_belltRender0,
		&m_belltRender1,
		&m_belltRender2,
		&m_belltRender3,
		&m_belltRender4,
		&m_belltRender5
	};
};

