#include "stdafx.h"
#include "GameClear.h"
#include "Title.h"

GameClear::GameClear()
{
	spriteRender.Init("Assets/sprite/GameClear.DDS", 1920.0f, 1080.0f);
}

GameClear::~GameClear()
{

}

void GameClear::Update()
{

	if (!g_pad.empty() && g_pad[0] != nullptr && g_pad[0]->IsTrigger(enButtonA))
	{
		NewGO<Title>(0, "Title");

		DeleteGO(this);

		
	}
}

void GameClear::Render(RenderContext& rc)
{
	spriteRender.Draw(rc);
}