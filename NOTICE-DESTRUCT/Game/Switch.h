#pragma once
class Switch:public IGameObject
{
public:
	Switch() {}
	~Switch() {}

	bool Start();
	void Update();
	void Render(RenderContext& rc);

	ModelRender m_modelRender;
};

