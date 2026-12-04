//スプライトの定数バッファ
cbuffer cb : register(b0)
{
    float4x4 mvp;       //MVP行列
    float4 mulColor;    //乗算カラー
};

//頂点シェーダーの入力
struct VSInput
{
    float4 pos : POSITION;
    float2 uv  : TEXCOORD;
};

//ピクセルシェーダーの入力
struct PSInput
{
    float4 pos : SV_POSITION;
    float2 uv  : TEXCOORD;
};

//ゲーム終了のときにするポストエフェクトの定数バッファ
cbuffer cb : register(b1)
{
    float drawingRate;//ポストエフェクト用イージング割合
    int drawingPostEffect;//描画するポストエフェクト
}

Texture2D<float4> g_sceneTexture : register(t0);
Texture2D<float4> g_bokeTexture : register(t1);

sampler g_sampler : register(s0);

float4 CalcVignette(PSInput In, float4 color);

//頂点シェーダー
PSInput VSMain(VSInput In)
{
    PSInput psIn;
    psIn.pos = mul(mvp, In.pos);
    psIn.uv = In.uv;
    return psIn;
}

//ピクセルシェーダー
float4 PSMain(PSInput In) : SV_Target0
{
    float4 originalColor = g_sceneTexture.Sample(g_sampler, In.uv);
    float4 targetColor;
    if (drawingPostEffect == 0)
    {
        targetColor = CalcVignette(In, originalColor);
    }
    else
    {
        targetColor = originalColor;
    }
    
    float4 finalColor = lerp(originalColor, targetColor, drawingRate);
    
    return finalColor;
}

//ビネット
float4 CalcVignette(PSInput In, float4 color)
{
    //UIの中心からの距離
    float dist = distance(In.uv, float2(0.5f, 0.5f));
    
    //ビネット描画する際に扱う値の設定
    float radius = 0.8f; //効果が及ぶ半径
    float softness = 0.5f; //協会のボケ具合
    
    //中心から外側に向かって滑らかにビネットが描画されるようにする
    float vignette = smoothstep(radius, radius - softness, dist);
    
    //現在の色とビネットの黒を描画割合に応じて線形補間する
    float3 vignetteColor = color.rgb * vignette;
    color.rgb = lerp(color.rgb, vignetteColor, drawingRate);

    return color;
}