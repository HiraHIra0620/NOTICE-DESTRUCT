#pragma once
class SEManager;

class Switch:public IGameObject
{
public:
	Switch() {}
	~Switch() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

	void SetNumber(int number)
	{
		m_switchNumber = number;
	}

	int GetNumber() const
	{
		return m_switchNumber;
	}

	void ProcessTransitionPushIdleState();

	int m_switchNumber = 0;
	
	SEManager* m_seManager;

	Vector3 m_position;
	Vector3 m_scale;

	Quaternion m_rotation;

	ModelRender m_modelRender;

	PhysicsStaticObject m_physicsStaticObject;
};

