#pragma once




class Player;
class GameOver : public IGameObject
{
public:
	GameOver();
	~GameOver();
	void Update();
	void Render(RenderContext& rc);
	


	Player* m_player = nullptr;
	SpriteRender spriteRender;






};

