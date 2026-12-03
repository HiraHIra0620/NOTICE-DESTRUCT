#pragma once
class Player;
class Itme;

class MainCamera:public IGameObject
{
public:
	MainCamera(){}
	~MainCamera(){}

	bool Start();
	void Update();
	void CameraMove();
	void SetAngle(float);

	Player* m_player;
	Itme* m_itme;

	Vector3 m_position;
	Vector3 m_target;
	Quaternion m_rotation;

	Vector3 stickR;
	float m_moveSpeed;

	float m_maxPitch = 80.0f; // 上下の上限値
	float m_yaw;              //カメラの上下
	float m_pitch;            //カメラの左右
	float m_angle = 1.0f;            // カメラの画角
};

