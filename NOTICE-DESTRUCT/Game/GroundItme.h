#pragma once
class GroundItme:public IGameObject
{
public:
	GroundItme()
	{
		m_modelRender.Init("Assets/modelData/TestObject.tkm");
	}
	~GroundItme()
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

	Vector3 m_position;
};

