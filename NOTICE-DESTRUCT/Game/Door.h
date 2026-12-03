#pragma once
class Door :public IGameObject
{
public:
	Door() {}
	~Door() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

	PhysicsStaticObject m_physicsStaticObject[3];

	ModelRender m_modelRender;     // ドア枠
	ModelRender m_leftDoorModel;   // 左扉
	ModelRender m_rightDoorModel;  // 右扉

	Vector3 m_framePosition;
	Vector3 m_LeftPosition;
	Vector3 m_RightPosition;

	float m_time;

	bool m_isOpened = false;
};
