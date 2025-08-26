#pragma once
#include "sound/SoundSource.h"

class Player;
class GameCamera;
class BackGround;
class GameOver;
class GameClear;
class Item;


class Game : public IGameObject
{
public:
	Game();
	~Game();
	void Update() override;
	
	void Render(RenderContext& rc) override;




private:
	Player* m_player;
	GameCamera* gameCamera;
	BackGround* backGround;
	GameOver* gameOver;
	Item* item;
	FontRender fontRender;
	

	

	int totalItemCount = 5; // ÉAÉCÉeÉÄÇÃëçêî
	




};


	



