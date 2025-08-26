#include "stdafx.h"
#include "item.h"
#include "Player.h"
#include "sound/SoundSource.h"
#include "sound/SoundEngine.h"




Item::Item()
{

	player = FindGO<Player>("BattleCharacter");

	m_modelRender.Init("Assets/modelData/item.tkm");

	g_soundEngine->ResistWaveFileBank(0, "Assets/sound/AS_139108_sound.wav");

	
}
Item::~Item()
{

}

void Item::Update()
{
	Move();

	Rotation();

	m_modelRender.Update();

	// 毎回取得することで安全性を高める
	auto player = FindGO<Player>("BattleCharacter");
	if (player == nullptr) {
		return; // プレイヤーが存在しないなら処理しない
	}


	Vector3 PlayerPos = player->m_position;

	Vector3 diff = PlayerPos - position;

	if (diff.Length() <= 120.0f)
	{

		SoundSource* se = NewGO<SoundSource>(0);

		se->Init(0);

		se->Play(false);

		se->SetVolume(3.5f);

		player->itemCount += 1;
		DeleteGO(this);
	}

	



}
void Item::Move()
{
	m_modelRender.SetPosition(position);
}
void Item::Rotation()
{
	rotation.AddRotationDegY(2.0f);

	m_modelRender.SetRotation(rotation);
}
void Item::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}