#pragma once
namespace nsK2EngineLow{
	/// <summary>
	/// ゲーム演出のときにするポストエフェクト
	/// </summary>
	class GameDirectionPostEffect : public Noncopyable
	{
	private://定数バッファ

		//ゲーム演出のときにするポストエフェクト用の定数バッファ
		struct GameDirectionPostEffectConstantBuffer
		{
			float drawingRate = 0.0f;//ポストエフェクト用イージング割合
			int drawingPostEffect = enGameDirectionPostEffect_None;//描画するポストエフェクト
		};

	public://列挙型

		//ゲーム演出のときにするポストエフェクト
		enum EnGameDirectionPostEffect
		{
			enGameDirectionPostEffect_Vignette,//ビネット
			enGameDirectionPostEffect_None//ポストエフェクト数
		};

		//描画を切り替える種類
		enum EnDrawingChangeType
		{
			enDrawingChangeType_In,//特定のポストエフェクトを徐々に描画する
			enDrawingChangeType_Out//特定のポストエフェクトを徐々に描画しなくする
		};

	public:
		/// <summary>
		/// 初期化
		/// </summary>
		void Init(RenderTarget& rt);

		/// <summary>
		/// 描画処理を実行
		/// </summary>
		/// <param name="rc">レンダーコンテキスト</param>
		/// <param name="rt">レンダリングターゲット</param>
		void Execute(RenderContext& rc, RenderTarget& rt);

		/// <summary>
		/// ゲーム演出のときに描画するポストエフェクトの設定
		/// </summary>
		/// <param name="enGameDirectionPostEffect">ゲーム終了のときに描画するポストエフェクト</param>
		void SetDrawingGameDirectionPostEffect(EnGameDirectionPostEffect enGameDirectionPostEffect)
		{
			m_gameDirectionPostEffectConstantBuffer.drawingPostEffect = enGameDirectionPostEffect;
			m_isFinishDrawingGameDirectionPostEffect = false;
		}

		/// <summary>
		/// 描画を切り替える種類の設定
		/// </summary>
		/// <param name="enDrawingChangeType">描画を切り替える種類</param>
		void SetDrawingChangeType(EnDrawingChangeType enDrawingChangeType)
		{
			m_drawingChangeType = enDrawingChangeType;
			m_isFinishDrawingGameDirectionPostEffect = false;
		}

		/// <summary>
		/// ゲーム演出のときにするポストエフェクトの描画が終わったか?
		/// </summary>
		/// <returns>trueならゲーム終了のときにするポストエフェクトの描画が終わっている</returns>
		bool IsFinishDrawingGameDirectionPostEffect() const
		{
			return m_isFinishDrawingGameDirectionPostEffect;
		}

	private://メンバ関数

		/// <summary>
		/// ゲーム演出のときにするポストエフェクト用のレンダリングターゲットの初期化
		/// </summary>
		/// <param name="rc">レンダリングターゲット</param>
		void InitGameDirectionPostEffectRenderTarget(RenderTarget& rt);

		/// <summary>
		/// ゲーム演出したときにするポストエフェクト用スプライトの設定
		/// </summary>
		/// <param name="rt">レンダリングターゲット</param>
		void SetGameDirectionPostEffectSprire(RenderTarget& rt);

		/// <summary>
		/// 最終合成用スプライトの設定
		/// </summary>
		/// <param name="rt">レンダリングターゲット</param>
		void SetFinalSprite(RenderTarget& rt);

		/// <summary>
		/// ゲーム演出のときにするポストエフェクトの定数バッファの取得
		/// </summary>
		/// <returns>ゲーム演出のときにするポストエフェクトの定数バッファ</returns>
		GameDirectionPostEffectConstantBuffer& GetGameDirectionPostEffectConstantBuffer()
		{
			return m_gameDirectionPostEffectConstantBuffer;
		}

	private://メンバ変数
		GameDirectionPostEffectConstantBuffer m_gameDirectionPostEffectConstantBuffer;//ゲーム演出のときに描画するポストエフェクトの定数バッファ
		RenderTarget m_gameDirectionPostEffectRenderTarget;//ゲーム演出のときに描画するポストエフェクト用レンダリングターゲット
		Sprite m_gameDirectionPostEffectSprite;//ゲーム演出したときにするポストエフェクト用スプライト
		Sprite m_finalSprite;//最終合成用スプライト
		EnDrawingChangeType m_drawingChangeType = enDrawingChangeType_In;//切り替える種類
		bool m_isFinishDrawingGameDirectionPostEffect = false;//ゲーム演出のときにするポストエフェクトの描画が終わったか?
	};
}

