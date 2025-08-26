#include "stdafx.h"
#include "BackGround.h"

BackGround::BackGround()
{
	m_modelRender.Init("Assets/modelData/stage.tkm");
	m_modelRender.Update();
	physicsStaticObject.CreateFromModel(m_modelRender.GetModel(), m_modelRender.GetModel().GetWorldMatrix());
	
}

BackGround::~BackGround()
{

}

void BackGround::Update()
{
	void Update();
}




void BackGround::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}