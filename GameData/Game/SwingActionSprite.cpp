#include "stdafx.h"
#include "SwingActionSprite.h"
#include "Game.h"
#include "PlayerSwingAction.h"

namespace {
	//Aボタン表示してスイングアクションを促すUI
	const float SWING_ACTION_PUSH_A_BUTTON_UI_WIDTH_AND_HEIGHT = 1024;//Aボタン表示してスイングアクションを促すUIの横幅と縦幅

	const Vector3 SWING_ACTION_PUSH_A_BUTTON_UI_INIT_POSITION{ 0.0f,-250.0f,0.0f };//Aボタン表示してスイングアクションを促すUIの初期位置

	const Vector3 SWING_ACTION_PUSH_A_BUTTON_UI_SCALE{ 0.1f,0.1f,0.1f };//Aボタン表示してスイングアクションを促すUIの大きさ

	//インパクトUI
	const float IMPACT_UI_WIDTH = 362;//インパクトUIの横幅

	const float IMPACT_UI_HEIGHT = 428;//インパクトUIの縦幅

	const Vector3 IMPACT_UI_INIT_POSITION = { -75.0f,-200.0f,0.0f };//インパクトUIの初期位置

	const Vector3 IMPACT_UI_SCALE = { 0.2f,0.2f,0.2f };//インパクトUIの大きさ

	//速度
	const float TIME_SPEED = 5.0f;//時間の進む速さ
}

//開始処理
bool SwingActionSprite::Start()
{
	//初期化
	Init();

	return true;
}

//更新処理
void SwingActionSprite::Update()
{
	if (m_swingAction->IsCanSwingRollUI())
	{
		m_elapsedTime += g_gameTime->GetFrameDeltaTime() * TIME_SPEED;

		if ((int)m_elapsedTime % 2 == 0)
		{
			m_isDrawingImpactUI = true;
		}
		else
		{
			m_isDrawingImpactUI = false;
		}

		//Aボタン表示してスイングアクションを促すUIの更新処理
		m_swingActionPushAButtonUI.Update();
	}
	else
	{
		m_elapsedTime = 0;
	}
}

//初期化
void SwingActionSprite::Init()
{
	//Aボタン表示してスイングアクションを促すUIの初期化
	InitSwingActionPushAButtonUI();

	//インパクトUIの初期化
	InitImpactUI();
}

//Aボタン表示してスイングアクションを促すUIの初期化
void SwingActionSprite::InitSwingActionPushAButtonUI()
{
	m_swingActionPushAButtonUI.Init(m_swingActionPushAButtonUIFilePath.c_str(), SWING_ACTION_PUSH_A_BUTTON_UI_WIDTH_AND_HEIGHT, SWING_ACTION_PUSH_A_BUTTON_UI_WIDTH_AND_HEIGHT);
	m_swingActionPushAButtonUI.SetPosition(SWING_ACTION_PUSH_A_BUTTON_UI_INIT_POSITION);
	m_swingActionPushAButtonUI.SetScale(SWING_ACTION_PUSH_A_BUTTON_UI_SCALE);
	m_swingActionPushAButtonUI.Update();
}

//インパクトUIの初期化
void SwingActionSprite::InitImpactUI()
{
	m_impactUI.Init(m_impactUIFilePath.c_str(), IMPACT_UI_WIDTH, IMPACT_UI_HEIGHT);
	m_impactUI.SetPosition(IMPACT_UI_INIT_POSITION);
	m_impactUI.SetScale(IMPACT_UI_SCALE);
	m_impactUI.Update();
}

//描画処理
void SwingActionSprite::Render(RenderContext& rc)
{
	if (m_swingAction == nullptr || m_game == nullptr) { return; }

	if (!m_game->IsFirstEnemyDirection())
	{
		if (m_swingAction->IsCanSwingRollUI())
		{
			m_swingActionPushAButtonUI.Draw(rc);

			if (m_isDrawingImpactUI)
			{
				m_impactUI.Draw(rc);
			}
		}
	}
}