#include "stdafx.h"
#include "Switch.h"

bool Switch::Start()
{
	return true;
}


void Switch::Update()
{

}


void Switch::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}