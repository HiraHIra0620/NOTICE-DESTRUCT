#pragma once

class Door :public IGameObject
{
public:
	Door() {}
	~Door() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

	ModelRender m_modelRender[3];     // 0(ドア枠),1(右ドア),2(左ドア)

	Vector3 m_position[3];
	Vector3 m_startPosition[3];
	Vector3 m_scale;
	Quaternion m_rotation;

	float m_time = 0.0f ;

	bool m_isOpened = false;

	PhysicsStaticObject m_physicsStaticObject[3];

};
