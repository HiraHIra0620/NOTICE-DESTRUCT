#include "stdafx.h"
#include "Stage.h"

bool Stage::Start()
{

	//m_physicsStaticObject.CreateFromModel(
	//	m_modelRender.GetModel(),m_modelRender.GetModel().GetWorldMatrix());
	
	// オブジェトに番号を設定
	//m_physicsStaticObject.GetbtCollisionObject()->setUserIndex(1);

	m_modelRender.SetShadowCasterFlag(false);
	//当たり判定を可視化する。
	//PhysicsWorld::GetInstance()->EnableDrawDebugWireFrame();


	return true;

}

void Stage::Update()
{
	
}

void Stage::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}