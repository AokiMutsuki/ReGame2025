#pragma once
#include "sound/SoundSource.h"


class Player;
class Game;

class Item : public IGameObject
{
public:
	Item();
	~Item();
	void Update();
	void Render(RenderContext& rc);
	void Move();
	void Rotation();

	ModelRender m_modelRender;
    Vector3 position;
	Vector3 firstPosition;
	Quaternion rotation;
	Player* player;
	SoundSource* se;
	
	


};

