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
	void StartCameraShake(float duration, float power); // 揺れの開始。
	void UpdateCameraShake(); // 揺れの更新。
	void SetAngle(float targetAngle);
	// ジャンプスケア用カメラ制御
	void StartJumpscareCamera(const Vector3& enemyPosition, Quaternion& enemyRotation);
	void UpdateJumpscareCamera();

	

	
	Player* m_player;
	Itme* m_itme;

	Vector3 m_position;
	Vector3 m_target;
	Quaternion m_rotation;
	Vector3 m_jumpscareCameraPosition;
	Vector3 m_jumpscareTarget;

	Vector3 stickR;

	bool m_isJumpscareCamera = false;

	float m_moveSpeed;
	float m_maxPitch = 80.0f; // 上下の上限値
	float m_yaw;              //カメラの上下
	float m_pitch;            //カメラの左右
	float m_angle = 1.0f;            // カメラの画角
	float m_shakeTimer = 0.0f;       // 揺れの残り時間
	float m_shakeDuration = 0.0f;   // 揺れの継続時間
	float m_shakePower = 0.0f;      // 揺れの強さ
	float m_jumpscareTimer = 0.0f;
};

