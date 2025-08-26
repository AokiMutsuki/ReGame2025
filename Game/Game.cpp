#include "stdafx.h"
#include "Game.h"
#include "player.h"
#include "BackGround.h"
#include "GameCamera.h"
#include "item.h"
#include "sound/SoundEngine.h"
#include "Title.h"
#include "GameClear.h"
#include "GameOver.h"


Game::Game()
{
  
    SkyCube* sky = NewGO<SkyCube>(0);



    m_player = NewGO<Player>(0, "BattleCharacter");

	gameCamera = NewGO<GameCamera>(0, "gamecamera");

	backGround = NewGO<BackGround>(0, "Stage");

    

	Item* item1 = NewGO<Item>(0, "item");
	item1->position = { 0.0f,25.0f,1100.0f };

	Item* item2 = NewGO<Item>(0, "item");
	item2->position = { 0.0f,420.0f,2460.0f };

    Item* item3 = NewGO<Item>(0, "item");
	item3->position = { 0.0f,740.0f,3950.0f };

	Item* item4 = NewGO<Item>(0, "item");
	item4->position = { 0.0f,-870.0f,4100.0f };
	
    Item* item5 = NewGO<Item>(0, "item");
	item5->position = { 0.0f,-380.0f,6500.0f };

}

Game::~Game()
{
    //プレイヤーを削除する。
    DeleteGO(m_player);

    //背景を削除する。
    DeleteGO(backGround);


    //カメラを削除する。
    DeleteGO(gameCamera);

    //アイテムを削除する。
    DeleteGO(FindGO<Item>("item"));
    DeleteGO(FindGO<Item>("item"));
    DeleteGO(FindGO<Item>("item"));
    DeleteGO(FindGO<Item>("item"));
    DeleteGO(FindGO<Item>("item"));


    

    }





void Game::Update()
{

    auto items = FindGOs<Item>("item");

    // Bボタンで強制クリア
    if (m_player->itemCount == 5)
    {
        NewGO<GameClear>(0, "GameClear");
        DeleteGO(this);
        return;
    }

    if (m_player->GetPosition().y <= -1500.0f)
    {
        NewGO<GameOver>(0, "GameOver");  // 
        DeleteGO(m_player);    // プレイヤー削除（任意）
        DeleteGO(this);
        


        for (auto item : items)
        {
            DeleteGO(item);

        }


    }

}

void Game::Render(RenderContext& rc)
{
	fontRender.Draw(rc);
}

