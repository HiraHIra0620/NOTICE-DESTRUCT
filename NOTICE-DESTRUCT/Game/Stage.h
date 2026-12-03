#pragma once
#include "tkFile/TknFile.h"
#include "AI/PathFinding/NaviMesh.h"

class Stage:public IGameObject
{
public:
	Stage()
	{
		m_navMesh.Init("Assets/modelData/Stage_Folder/test.tkn");

		m_modelRender.Init("Assets/modelData/Stage_Folder/Stage.tkm"); 
	}
	~Stage(){}


	bool Start();
	void Update();
	void Render(RenderContext& rc);
	const nsAI::NaviMesh& GetNaviMesh()const
	{
		return m_navMesh;
	}

	Quaternion m_rotation;
	Vector3 m_position;
	PhysicsStaticObject m_physicsStaticObject;
	
private:
	TknFile m_tknFile;
	nsAI::NaviMesh m_navMesh;
	ModelRender m_modelRender;
};