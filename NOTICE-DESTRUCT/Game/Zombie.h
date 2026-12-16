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

	const char* GetModelFilePath() override 
	{
		return "Assets/modelData/Enemy_Folder/Enemy.tkm";
	}
	
	AnimationClip* GetAnimationClip() override
	{
		return m_animClips;
	}

	const int* GetEnAnimation()
	{
		return &m_numAnimation;
	}

	const char* GetAnimationFilePath(EnAnimationClip fileNumber) override
	{
		switch (fileNumber)
		{
		case enAnimationClip_idle:
			return "Assets/animData/zombieIdle.tka";
			break;
		case enAnimationClip_Run:
			return "Assets/animData/zombieRun.tka";
			break;
		case enAnimationClip_Dying:
			return "Assets/animData/zombieDying.tka";
			break;
		default:
			return "Assets/animData/zombieIdle.tka";
			break;
		}
	}

	
	SoundSource* m_footstepSE = nullptr; // 足音

	const int m_numAnimation = enAnimationClip_Num;

	void OnDead() override;
};

