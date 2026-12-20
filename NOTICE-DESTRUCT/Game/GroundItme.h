#pragma once
class SEManager;

class GroundItme:public IGameObject
{
public:
	GroundItme() {}
	~GroundItme()
	{
		m_physicsGhostObject.Release();
	}

	bool Start();
	void Update();
	void Render(RenderContext& rc);
	void SetPosition(const Vector3& position);
	void SetRotation(const Quaternion& rotation);
	void SetScale(const Vector3& scale);
	void PickUp();

	SEManager* m_seManager;

	ModelRender m_modelRender;
	PhysicsGhostObject m_physicsGhostObject;// ゴーストオブジェクト。

	Vector3 m_position;
	Quaternion m_rotation = Quaternion::Identity;
	Vector3 m_scale = Vector3::One;
};