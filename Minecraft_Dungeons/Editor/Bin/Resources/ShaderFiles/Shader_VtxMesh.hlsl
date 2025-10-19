
#include "Engine_Shader_Defines.hlsli"

matrix g_matWorld, g_matView, g_matProj;

float g_fFar;
float g_fTime;
float g_fDeltaU;
float g_fDeltaV;
float g_fDisolveRatio;

float2 g_vClipBoxSize;
float2 g_vClipBoxLTPos;

texture2D g_DiffuseTexture;
texture2D g_MaskingTexture;
texture2D g_ClippingTexture;
texture2D g_DisolveTexture;
texture2D g_NormalTexture;

struct VS_IN
{
    float3 vPosition : POSITION;
    float3 vNormal : NORMAL;
    float3 vTangent : TANGENT;
    float3 vBinormal : BINORMAL;
    float2 vTexcoord : TEXCOORD0;
};

struct VS_OUT
{
    float4 vPosition : SV_POSITION;
    float3 vNormal : NORMAL;
    float3 vTangent : TANGENT;
    float3 vBinormal : BINORMAL;
    float2 vTexcoord : TEXCOORD0;
    float4 vWorldPos : TEXCOORD1;
    float4 vProjPos : TEXCOORD2;
};

struct VS_OUT_SHADOW
{
    float4 vPosition : SV_POSITION;
    float4 vProjPos : TEXCOORD0;
};


VS_OUT_SHADOW VS_MAIN_SHADOW(VS_IN In)
{
    VS_OUT_SHADOW Out;

    matrix matWV, matWVP;
    
    matWV = mul(g_matWorld, g_matView);
    matWVP = mul(matWV, g_matProj);
    
    Out.vPosition = mul(vector(In.vPosition, 1.f), matWVP);
    Out.vProjPos = Out.vPosition;

    return Out;
}
VS_OUT VS_MAIN(VS_IN In)
{
    VS_OUT Out;
    
    matrix matWV, matWVP;
    matWV = mul(g_matWorld, g_matView);
    matWVP = mul(matWV, g_matProj);
    
    Out.vPosition = mul(vector(In.vPosition, 1.f), matWVP);
    Out.vNormal =  normalize(mul(vector(In.vNormal, 0.f), g_matWorld)).xyz;
    Out.vTangent = normalize(mul(vector(In.vTangent, 0.f), g_matWorld)).xyz;
    Out.vBinormal = normalize(mul(vector(In.vBinormal, 0.f), g_matWorld)).xyz;
    Out.vTexcoord = In.vTexcoord;
    Out.vWorldPos = mul(vector(In.vPosition, 1.f), g_matWorld);
    Out.vProjPos = Out.vPosition;
    return Out;
}

struct PS_IN
{
    float4 vPosition : SV_POSITION;
    float3 vNormal  : NORMAL;
    float3 vTangent : TANGENT;
    float3 vBinormal : BINORMAL;
    float2 vTexcoord : TEXCOORD0;
    float4 vWorldPos : TEXCOORD1;
    float4 vProjPos : TEXCOORD2;
};

struct PS_OUT
{
    float4 vDiffuse : SV_TARGET0;
    float4 vNormal : SV_TARGET1;
    float4 vDepth : SV_TARGET2;
};

PS_OUT PS_MAIN(PS_IN In)
{
    PS_OUT Out;

    vector vMtrlDiffuse = g_DiffuseTexture.Sample(DefaultSampler, In.vTexcoord);
    if (vMtrlDiffuse.a < 0.4f) { discard; }
    
    vector vNormalDesc = g_NormalTexture.Sample(MirrorSampler, In.vTexcoord);
    float3x3 WorldMatrix = float3x3(In.vTangent, In.vBinormal * -1.f, In.vNormal);
    
    float3 vNormal = mul(vNormalDesc.xyz * 2.f - 1.f, WorldMatrix);
    
    Out.vDiffuse = vMtrlDiffuse;
    /* -1 ~ 1 을 0 ~ 1로 변환 */
    Out.vNormal = float4(vNormal * 0.5f + 0.5f, 0.f);
    Out.vDepth = float4(In.vProjPos.z / In.vProjPos.w, In.vProjPos.w / g_fFar, 0.0f, 0.0f);
    return Out;
}

struct PS_IN_SHADOW
{
    float4 vPosition : SV_POSITION;
    float4 vProjPos : TEXCOORD0;
};

struct PS_OUT_SHADOW
{
    float4 vShadowLightDepth : SV_TARGET0;
};

PS_OUT_SHADOW PS_MAIN_SHADOW(PS_IN_SHADOW In)
{
    PS_OUT_SHADOW Out = (PS_OUT_SHADOW) 0;
    
    Out.vShadowLightDepth.x = In.vProjPos.w / g_fFar;
    
    return Out;
}

struct VS_OUT_EFFECT
{
    float4 vPosition : SV_POSITION;
    float2 vTexcoord : TEXCOORD0;
};
struct PS_IN_EFFECT
{
    float4 vPosition : SV_POSITION;
    float2 vTexcoord : TEXCOORD0;
};
struct PS_OUT_EFFECT
{
    float4 vColor : SV_TARGET0;
};

VS_OUT_EFFECT VS_EFFECT(VS_IN In)
{
    VS_OUT_EFFECT Out;
  
    matrix matWV, matWVP;
    
    matWV = mul(g_matWorld, g_matView);
    matWVP = mul(matWV, g_matProj);
    
    Out.vPosition = mul(vector(In.vPosition, 1.f), matWVP);
    Out.vTexcoord = In.vTexcoord;

    return Out;
}

PS_OUT_EFFECT PS_EFFECT_MASKING(PS_IN_EFFECT In)
{
    PS_OUT_EFFECT Out;
    
    float2 uv = In.vTexcoord;
    uv.x += g_fDeltaU * g_fTime;
    uv.y += g_fDeltaV * g_fTime;

    vector vDiffuse = g_DiffuseTexture.Sample(DefaultSampler, In.vTexcoord);
    vector vMasking = g_MaskingTexture.Sample(DefaultSampler, uv);
    float2 vClipBoxUV = g_vClipBoxLTPos + g_vClipBoxSize * In.vTexcoord;
    vector vClipCell = g_ClippingTexture.Sample(DefaultSampler, vClipBoxUV);
    vector vDisolveCell = g_DisolveTexture.Sample(DefaultSampler, In.vTexcoord);
    
    //vMasking *= vClipCell;
    clip(vMasking.r - 0.01f);
    
    //vDiffuse.a = saturate(vDiffuse.a * vMasking.r * vClipCell.r - vDisolveCell.r * g_fDisolveRatio);
    vDiffuse.a = vDiffuse.a * vMasking.r * vClipCell.r;
    
    if (vDiffuse.a < 0.1)
    {
        discard;
    }
    
    Out.vColor = vDiffuse;
    
    return Out;
}

PS_OUT_EFFECT PS_EFFECT_DIFFUSE(PS_IN_EFFECT In)
{
    PS_OUT_EFFECT Out;
    
    float2 uv = In.vTexcoord;
    uv.x += g_fDeltaU * g_fTime;
    uv.y += g_fDeltaV * g_fTime;

    vector vDiffuse = g_DiffuseTexture.Sample(DefaultSampler, uv);
    vector vMasking = g_MaskingTexture.Sample(DefaultSampler, In.vTexcoord);
    
    float2 vClipBoxUV = g_vClipBoxLTPos + g_vClipBoxSize * In.vTexcoord;
    vector vClipCell = g_ClippingTexture.Sample(DefaultSampler, vClipBoxUV);
    vector vDisolveCell = g_DisolveTexture.Sample(DefaultSampler, In.vTexcoord);
    
    //vMasking *= vClipCell;
    clip(vMasking.r - 0.01f);
    
    //vDiffuse.a = saturate(vDiffuse.a * vMasking.r * vClipCell.r - vDisolveCell.r * g_fDisolveRatio);
    vDiffuse.a = vDiffuse.a * vMasking.r * vClipCell.r;
    
    if (vDiffuse.a < 0.1)
    {
        discard;
    }

    Out.vColor = vDiffuse;
    
    return Out;
}

technique11 MeshTechnique11
{
    pass MeshPass // 0
    {
        SetRasterizerState(RS_Default);
        SetDepthStencilState(DSS_Default, 0);
        SetBlendState(BS_None, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);
        VertexShader = compile vs_5_0 VS_MAIN();
        GeometryShader = NULL;
        PixelShader = compile ps_5_0 PS_MAIN();
    }

    pass ShadowPass
    {
        SetRasterizerState(RS_Default);
        SetDepthStencilState(DSS_Default, 0);
        SetBlendState(BS_None, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);
        VertexShader = compile vs_5_0 VS_MAIN_SHADOW();
        GeometryShader = NULL;
        PixelShader = compile ps_5_0 PS_MAIN_SHADOW();
    }
 
    pass SkyBoxPass // 2
    {
        SetRasterizerState(RS_Nocull);
        SetDepthStencilState(DSS_None, 0);
        SetBlendState(BS_None, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);
        VertexShader = compile vs_5_0 VS_MAIN();
        GeometryShader = NULL;
        PixelShader = compile ps_5_0 PS_MAIN();
    }

    pass ALPHABlendPass // 3
    {
        SetRasterizerState(RS_Nocull_Wireframe);
        SetDepthStencilState(DSS_Default, 0);
        SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);
        VertexShader = compile vs_5_0 VS_MAIN();
        GeometryShader = NULL;
        PixelShader = compile ps_5_0 PS_MAIN();
    }


    pass EffectPass_MASKING // 4
    {
        SetRasterizerState(RS_Nocull);
        SetDepthStencilState(DSS_Effect, 0);
        SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);
        VertexShader = compile vs_5_0 VS_EFFECT();
        GeometryShader = NULL;
        PixelShader = compile ps_5_0 PS_EFFECT_MASKING();
    }
    pass EffectPass_DIFFUSE // 5
    {
        SetRasterizerState(RS_Nocull);
        SetDepthStencilState(DSS_Effect, 0);
        SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);
        VertexShader = compile vs_5_0 VS_EFFECT();
        GeometryShader = NULL;
        PixelShader = compile ps_5_0 PS_EFFECT_DIFFUSE();
    }
    pass EffectPass_MASKING_Cull // 6
    {
        SetRasterizerState(RS_Default);
        SetDepthStencilState(DSS_Effect, 0);
        SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);
        VertexShader = compile vs_5_0 VS_EFFECT();
        GeometryShader = NULL;
        PixelShader = compile ps_5_0 PS_EFFECT_MASKING();
    }
    pass EffectPass_DIFFUSE_Cull // 7
    {
        SetRasterizerState(RS_Default);
        SetDepthStencilState(DSS_Effect, 0);
        SetBlendState(BS_AlphaBlend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);
        VertexShader = compile vs_5_0 VS_EFFECT();
        GeometryShader = NULL;
        PixelShader = compile ps_5_0 PS_EFFECT_DIFFUSE();
    }
}
