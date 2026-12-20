#pragma once
class SEManager;

class Door :public IGameObject
{
public:
	Door() {}
	~Door() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

	void SetNumber(int number)
	{
		m_doorNumber = number;
	}

	int GetNumber() const
	{
		return m_doorNumber;
	}

	void NotifyOpen(); // 開く

	SEManager* m_seManager;

	ModelRender m_modelRender[3];     // 0(ドア枠),1(右ドア),2(左ドア)

	Vector3 m_position[3];
	Vector3 m_startPosition[3];
	Vector3 m_scale;

	Quaternion m_rotation;
	Quaternion m_doorRotation;

	int m_doorNumber = 0;

	float m_time = 0.0f ;

	bool m_isOpened = false;  // 開いているか
	bool m_isOpening = false; // 開いている最中か

	PhysicsStaticObject m_physicsStaticObject[3];

};
