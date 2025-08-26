#pragma once


class Player : public IGameObject
{
public:
	Player();
	~Player();
	void Update();
	void Render(RenderContext& renderContext);
	void Move();
	void Rotation();
	void ManageState();
	void PlayAnimation();
	

	ModelRender m_modelRender;
	Vector3 m_position;
	
	
	enum EnAnimationClip {		//アニメーション。
		enAnimationClip_Idle,
		enAnimationClip_Walk,
		enAnimationClip_Jump,
		enAnimationClip_Run,
		enAnimationClip_Num


	};
	AnimationClip m_animationClips[enAnimationClip_Num];		//アニメーションクリップ。


	CharacterController characterController;
	Vector3 m_moveSpeed;
	Quaternion rotation;
	int playerState = 0;
	int itemCount = 0;


	SpriteRender m_gameClearSprite;
	int totalItemCount = 5;
	bool gameClearTriggered = false;


	FontRender m_fontRender;
	Vector3 nDoubleJumped;
	bool canDoubleJump = false;
	bool hasDoubleJumped = false;
	bool isDashing = false;
	float DishspeedMultiplier = 3.0f;


	Vector3 initialPosition;
	bool returnedToStart = false;
	Vector3 GetPosition() const;






};

