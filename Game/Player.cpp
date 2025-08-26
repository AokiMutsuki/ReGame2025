#include "stdafx.h"
#include "Player.h"
#include "GameClear.h"
#include "GameOver.h"

Player::Player()
{
	m_animationClips[enAnimationClip_Idle].Load("Assets/animData/idle.tka");
	m_animationClips[enAnimationClip_Idle].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Walk].Load("Assets/animData/walk.tka");
	m_animationClips[enAnimationClip_Walk].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Jump].Load("Assets/animData/jump.tka");
	m_animationClips[enAnimationClip_Jump].SetLoopFlag(false);
	m_animationClips[enAnimationClip_Run].Load("Assets/animData/run.tka");
	m_animationClips[enAnimationClip_Run].SetLoopFlag(false);

	
	m_modelRender.Init("Assets/modelData/unityChan.tkm", m_animationClips, enAnimationClip_Num, enModelUpAxisY);
	
	characterController.Init(25.0f, 75.0f, m_position);

	initialPosition = m_position;
}

Player::~Player()
{

}




void Player::Update()
{
	Move();

	Rotation();

	ManageState();

	PlayAnimation();

	m_modelRender.Update();

	if (itemCount >= totalItemCount && !gameClearTriggered)
	{
		m_gameClearSprite.Init("Assets/sprite/GameClear.dds", 0.0f, 0.0f);
		gameClearTriggered = true;
	}
	if (itemCount >= 5 && !returnedToStart)
	{
		m_position = initialPosition;
		characterController.SetPosition(m_position);
		m_modelRender.SetPosition(m_position);
		returnedToStart = true;
	}
	


	
}





void Player::Move()
{


	//座標を絵描きさんに教える。

	m_moveSpeed.x = 0.0f;
	m_moveSpeed.z = 0.0f;

	Vector3 stickL;
	stickL.x = g_pad[0]->GetLStickXF();
	stickL.y = g_pad[0]->GetLStickYF();

	Vector3 forward = g_camera3D->GetForward();
	Vector3 right = g_camera3D->GetRight();

	forward.y = 0.0f;
	right.y = 0.0f;

	isDashing = g_pad[0]->IsPress(enButtonY);

	float moveSpeedBase = isDashing ? 240.0f : 120.0f;

	right *= stickL.x * moveSpeedBase;
	forward *= stickL.y * moveSpeedBase;

	m_moveSpeed += right + forward;

	if (characterController.IsOnGround())
	{
		m_moveSpeed.y = 0.0f;
		hasDoubleJumped = false;
		canDoubleJump = true;

		if (canDoubleJump && !hasDoubleJumped && g_pad[0]->IsTrigger(enButtonA))
		{
			m_moveSpeed.y = 210.0f;

		}
		
	}
	
	else
	{
		m_moveSpeed.y -= 2.5f;

		if (canDoubleJump && !hasDoubleJumped && g_pad[0]->IsTrigger(enButtonA))
		{
			m_moveSpeed.y = 210.0f;
			hasDoubleJumped = true;
			canDoubleJump = false;

		}

	}
	m_position = characterController.Execute(m_moveSpeed, 1.5f / 60.0f);

	m_modelRender.SetPosition(m_position);
}
void Player::Rotation()
{
	if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
	{
		rotation.SetRotationYFromDirectionXZ(m_moveSpeed);
		m_modelRender.SetRotation(rotation);
	}
}



//ステート管理。
void Player::ManageState()
{
	//地面に付いていなかったら。
	if (characterController.IsOnGround() == false)
	{
		//ステートを1(ジャンプ中)にする。
		playerState = 1;
	}
	if (characterController.IsOnGround()== false)
	{
		playerState = 4;

		if (!characterController.IsOnGround())
		{
			playerState = hasDoubleJumped ? 3 : 1;
			return;
		}

		if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
		{
			playerState = isDashing ? 4 : 2; 
		}
		else
		{
			playerState = 0;
		}
		

	}

	//地面に付いていたら。
	//xかzの移動速度があったら(スティックの入力があったら)。
	if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
	{
		//ステートを2(歩き)にする。
		playerState = 2;
	}
	//xとzの移動速度が無かったら(スティックの入力が無かったら)。
	else
	{
		//ステートを0(待機)にする。
		playerState = 0;
	}
}

//アニメーションの再生。
void Player::PlayAnimation()
{
	//switch文。
	switch (playerState) {
		//プレイヤーステートが0(待機)だったら。
	case 0:
		//待機アニメーションを再生する。
		m_modelRender.PlayAnimation(enAnimationClip_Idle);
		break;
		//プレイヤーステートが1(ジャンプ中)だったら。
	case 1:
		//ジャンプアニメーションを再生する。
		m_modelRender.PlayAnimation(enAnimationClip_Jump);
		break;
		//プレイヤーステートが2(歩き)だったら。
	case 2:
		//歩きアニメーションを再生する。
		m_modelRender.PlayAnimation(enAnimationClip_Walk);
		break;
	case 3:
		// 二段ジャンプアニメーション（別途用意していれば）
		m_modelRender.PlayAnimation(enAnimationClip_Jump);
		break;
	case 4:
		m_modelRender.PlayAnimation(enAnimationClip_Run);
		break;

		


	}
}

Vector3 Player::GetPosition() const {
	return m_position;
}




void Player::Render(RenderContext& rc)
{

	//モデルを表示する。
	m_modelRender.Draw(rc);
	//表示する座標を設定する。	
	wchar_t bu[129];
	m_fontRender.SetPosition({ -600.0f,100.0f,0.0f });
	//表示する色を設定する。
	m_fontRender.SetColor(g_vec4White);
	// プレイヤーの座標を取得
	Vector3 pos = m_position;
	// 座標を文字列に変換   
	swprintf(bu, 129, L"Player Pos: X=%.1f Y=%.1f Z=%.1f\nDoubleJumped: %s",
		pos.x, pos.y, pos.z,
		hasDoubleJumped ? L"Yes" : L"No");
    // テキストをセット
	m_fontRender.SetText(bu);
	m_fontRender.Draw(rc); // ← こちらがフォント描画


}