#include "k2EngineLowPreCompile.h"
#include "GameDirectionPostEffect.h"

namespace nsK2EngineLow
{
	//初期化
	void GameDirectionPostEffect::Init(RenderTarget& rt)
	{
		//ゲーム演出のときにするポストエフェクト用レンダリングターゲットの初期化
		InitGameDirectionPostEffectRenderTarget(rt);

		//ゲーム演出したときにするポストエフェクト用スプライトの設定
		SetGameDirectionPostEffectSprire(rt);

		//最終合成用スプライトの設定
		SetFinalSprite(rt);
	}

	//ゲーム演出のときにするポストエフェクト用のレンダリングターゲットの初期化
	void GameDirectionPostEffect::InitGameDirectionPostEffectRenderTarget(RenderTarget& rt)
	{
		//ゲーム演出のときにするポストエフェクト用レンダリングターゲットの作成
		m_gameDirectionPostEffectRenderTarget.Create(
			rt.GetWidth(),
			rt.GetHeight(),
			1,
			1,
			DXGI_FORMAT_R32G32B32A32_FLOAT,
			DXGI_FORMAT_D32_FLOAT
		);
	}

	//ボケ化スプライトの設定
	void GameDirectionPostEffect::SetGameDirectionPostEffectSprire(RenderTarget& rt)
	{
		//スプライトの初期化
		SpriteInitData bokeSpriteInitData;
		//ポストエフェクト用のシェーダーを使用する
		bokeSpriteInitData.m_fxFilePath = "Assets/shader/gameDirectionPostEffect.fx";
		bokeSpriteInitData.m_vsEntryPointFunc = "VSMain";
		bokeSpriteInitData.m_psEntryPoinFunc = "PSMain";
		//解像度はメインレンダリングターゲットの幅と高さ
		bokeSpriteInitData.m_width = rt.GetWidth();
		bokeSpriteInitData.m_height = rt.GetHeight();
		//テクスチャはメインレンダリングターゲット
		bokeSpriteInitData.m_textures[0] = &rt.GetRenderTargetTexture();
		//レンダリングターゲットのフォーマット
		bokeSpriteInitData.m_colorBufferFormat[0] = DXGI_FORMAT_R32G32B32A32_FLOAT;
		//定数バッファの設定
		bokeSpriteInitData.m_expandConstantBuffer = &GetGameDirectionPostEffectConstantBuffer();
		bokeSpriteInitData.m_expandConstantBufferSize = sizeof(GetGameDirectionPostEffectConstantBuffer());
		//初期化
		m_gameDirectionPostEffectSprite.Init(bokeSpriteInitData);
	}

	//最終合成用スプライトの設定
	void GameDirectionPostEffect::SetFinalSprite(RenderTarget& rt)
	{
		//スプライトの初期化
		SpriteInitData finalSpriteInitData;
		//テクスチャはガウシアンブラー
		finalSpriteInitData.m_textures[0] = &m_gameDirectionPostEffectRenderTarget.GetRenderTargetTexture();
		//解像度はメインレンダリングターゲットの幅と高さ
		finalSpriteInitData.m_width = rt.GetWidth();
		finalSpriteInitData.m_height = rt.GetHeight();
		//2D用のシェーダーを使用する
		finalSpriteInitData.m_fxFilePath = "Assets/shader/sprite.fx";
		finalSpriteInitData.m_vsEntryPointFunc = "VSMain";
		finalSpriteInitData.m_psEntryPoinFunc = "PSMain";
		//加算描画
		finalSpriteInitData.m_alphaBlendMode = AlphaBlendMode_None;
		//レンダリングターゲットのフォーマット
		finalSpriteInitData.m_colorBufferFormat[0] = DXGI_FORMAT_R32G32B32A32_FLOAT;
		//初期化
		m_finalSprite.Init(finalSpriteInitData);
	}

	//描画処理を実行
	void GameDirectionPostEffect::Execute(RenderContext& rc, RenderTarget& rt)
	{
		//ポストエフェクトを描画しないなら処理しない
		if (m_gameDirectionPostEffectConstantBuffer.drawingPostEffect == enGameDirectionPostEffect_None)
		{
			m_gameDirectionPostEffectConstantBuffer.drawingRate = 0.0f;
			m_isFinishDrawingGameDirectionPostEffect = false;
			m_drawingChangeType = enDrawingChangeType_In;
			return;
		}

		if (!m_isFinishDrawingGameDirectionPostEffect)
		{
			if (m_drawingChangeType == enDrawingChangeType_In)
			{
				m_gameDirectionPostEffectConstantBuffer.drawingRate += 2.5f * g_gameTime->GetFrameDeltaTime();

				if (m_gameDirectionPostEffectConstantBuffer.drawingRate > 0.99f)
				{
					m_gameDirectionPostEffectConstantBuffer.drawingRate = 0.99f;
					m_isFinishDrawingGameDirectionPostEffect = true;
				}
			}
			else if (m_drawingChangeType == enDrawingChangeType_Out)
			{
				m_gameDirectionPostEffectConstantBuffer.drawingRate -= 2.5f * g_gameTime->GetFrameDeltaTime();

				if (m_gameDirectionPostEffectConstantBuffer.drawingRate < 0.0f)
				{
					m_gameDirectionPostEffectConstantBuffer.drawingRate = 0.0f;
					m_isFinishDrawingGameDirectionPostEffect = true;
					m_gameDirectionPostEffectConstantBuffer.drawingPostEffect = enGameDirectionPostEffect_None;
				}
			}
		}

		//レンダリングターゲットとして利用できるまで待つ
		rc.WaitUntilToPossibleSetRenderTarget(m_gameDirectionPostEffectRenderTarget);
		//レンダリングターゲットを設定
		rc.SetRenderTargetAndViewport(m_gameDirectionPostEffectRenderTarget);
		//レンダリングターゲットをクリア
		rc.ClearRenderTargetView(m_gameDirectionPostEffectRenderTarget);

		//ポストエフェクトの描画
		m_gameDirectionPostEffectSprite.Draw(rc);

		//レンダリングターゲットへの書き込み終了待ち
		rc.WaitUntilFinishDrawingToRenderTarget(m_gameDirectionPostEffectRenderTarget);
		//ターゲットをメインに戻す
		rc.WaitUntilToPossibleSetRenderTarget(rt);
		//レンダリングターゲットを設定
		rc.SetRenderTargetAndViewport(rt);

		//最終合成用スプライトの描画
		m_finalSprite.Draw(rc);

		//レンダリングターゲットへの書き込み終了待ち
		rc.WaitUntilFinishDrawingToRenderTarget(rt);
	}
}