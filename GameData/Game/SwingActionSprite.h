#pragma once
/// <summary>
/// スイングアクションのときに表示するスプライト
/// </summary>
class Game;
class PlayerSwingAction;
class SwingActionSprite : public IGameObject
{
public:
	SwingActionSprite() {};//コンストラクタ
	~SwingActionSprite() {};//デストラクタ

	bool Start();//開始処理
	void Update();//更新処理
	void Render(RenderContext& rc);//描画処理

private://メンバ変数

	/// <summary>
	/// 初期化
	/// </summary>
	void Init();

	/// <summary>
	/// Aボタン表示してスイングアクションを促すUIの初期化
	/// </summary>
	void InitSwingActionPushAButtonUI();

	/// <summary>
	/// インパクトUIの初期化
	/// </summary>
	void InitImpactUI();

public://メンバ関数

	/// <summary>
	/// スイングアクションのポインタの設定
	/// </summary>
	/// <param name="playerSwingAction">スイングアクションのポインタ</param>
	void SetSwingActionPtr(PlayerSwingAction* swingAction)
	{
		m_swingAction = swingAction;
	}

	/// <summary>
	/// スイングアクションのポインタの取得
	/// </summary>
	/// <returns>スイングアクションのポインタ</returns>
	PlayerSwingAction* GetSwingActionPtr() const
	{
		return m_swingAction;
	}

	/// <summary>
	/// ゲーム全体を管理するクラスのポインタの設定
	/// </summary>
	/// <param name="game">ゲーム全体を管理するクラスのポインタ</param>
	void SetGamePtr(Game* game)
	{
		m_game = game;
	}

	/// <summary>
	/// ゲーム全体を管理するクラスのポインタの取得
	/// </summary>
	/// <returns>ゲーム全体を管理するクラスのポインタ</returns>
	Game* GetGamePtr() const
	{
		return m_game;
	}

private://メンバ変数
	SpriteRender m_swingActionPushAButtonUI;//Aボタン表示してスイングアクションを促すUI
	SpriteRender m_impactUI;//インパクトUI
	float m_elapsedTime;//経過時間
	bool m_isDrawingImpactUI;//インパクトUIを描画するか？
	PlayerSwingAction* m_swingAction = nullptr;//スイングアクションのポインタ
	Game* m_game = nullptr;//ゲーム全体を管理するクラスのポインタ

private://表示するUIのファイルパス用のメンバ変数
	const std::string m_swingActionPushAButtonUIFilePath = "Assets/sprite/gamepad/inputAfter/button/aButton.dds";//Aボタン表示してスイングアクションを促すUIのファイルパス
	const std::string m_impactUIFilePath = "Assets/sprite/impact/impact.dds";//インパクトUIのファイルパス
};

