#include "stdafx.h"
#include "GameOver.h"
#include "Title.h"
#include "Game.h"
#include "Player.h"


GameOver::GameOver()
{
	spriteRender.Init("Assets/sprite/GameOver.DDS",1980.0f , 1020.0f);
    


}
GameOver::~GameOver()
{

}

void GameOver::Update()
{
	
    

        // Bボタンでタイトル画面に戻る
        if (g_pad[0]->IsTrigger(enButtonB)) {
            NewGO<Title>(0, "Title");    // Titleクラスを生成
            DeleteGO(this);              // GameOver画面を削除
            return;
        }
    //}
 
    if (m_player == nullptr) {
        m_player = FindGO<Player>("BattleCharacter");
        if (m_player == nullptr) return;
    }
    

    
}

void GameOver::Render(RenderContext& rc)
{
	spriteRender.Draw(rc);
}