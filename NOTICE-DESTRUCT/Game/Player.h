#pragma once
class SEManager;

class Player:public IGameObject
{
public:
	Player() {}
	~Player() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

	void SetPosition(Vector3);
	Vector3 GetPosition()const;

	SEManager* m_seManager = nullptr;
	SoundSource* m_footstepSE = nullptr;

	ModelRender m_modelRender;
	CharacterController characterController;  //キャラクターコントローラー。

	Vector3 m_position;
	Quaternion m_rotation;

	Vector3 stickL;
	Vector3 m_moveSpeed;
};