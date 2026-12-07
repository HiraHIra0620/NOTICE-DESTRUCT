#pragma once
class Switch:public IGameObject
{
public:
	Switch() {}
	~Switch() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

	Vector3 m_position;
	Vector3 m_scale;
	Quaternion m_rotation;

	ModelRender m_modelRender;

	PhysicsStaticObject m_physicsStaticObject;
};

