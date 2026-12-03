#pragma once
class Ammo :public IGameObject
{
public:
	Ammo()
	{
		m_modelRender.Init("Assets/modelData/TestObject.tkm");
	}
	~Ammo()
	{
		m_physicsGhostObject.Release();
	}

	bool Start();
	void Update();
	void Render(RenderContext& rc);
	void SetPosition(Vector3);
	void PickUp();

	ModelRender m_modelRender;
	PhysicsGhostObject m_physicsGhostObject;// ゴーストオブジェクト。
	PhysicsStaticObject physicsStaticObject;

	Vector3 m_position;
};

