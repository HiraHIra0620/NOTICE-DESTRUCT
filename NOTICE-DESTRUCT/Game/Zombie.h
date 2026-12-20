#pragma once
#include "EnemyBase.h"
#include <random>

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
		case enAnimationClip_Run:
			return "Assets/animData/zombieRun.tka";
		case enAnimationClip_Dying:
			return "Assets/animData/zombieDying.tka";
		default:
			return "Assets/animData/zombieIdle.tka";
		}
	}

	const int m_numAnimation = enAnimationClip_Num;

	void OnDead() override;

private:
	void UpdateWander();
	bool TryPickNewWanderTarget();

	Vector3 m_spawnPosition = Vector3::Zero;
	Vector3 m_wanderTarget = Vector3::Zero;
	bool m_hasWanderTarget = false;
	float m_wanderWaitTimer = 0.0f;
	float m_wanderRepathTimer = 0.0f;
	std::mt19937 m_rng;
	bool m_rngInitialized = false;

	SoundSource* m_footstepSE = nullptr;
};