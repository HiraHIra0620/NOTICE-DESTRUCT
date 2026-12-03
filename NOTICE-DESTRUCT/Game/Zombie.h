#pragma once
#include "EnemyBase.h"

class Zombie:public EnemyBase
{
public:
	Zombie(){}
	~Zombie(){}

	bool OnStart()override;
	void Update() override;

	void SetPosition(const Vector3& position) override
	{
		m_position = position;
	}

	const char* GetModelFilePath() override {

		return "Assets/modelData/Enemy_Folder/Enemy.tkm";
	}
	
	void OnDead() override;
};

