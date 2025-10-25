
#include "Engine_Shader_Defines.hlsli"

matrix g_matWorld, g_matView, g_matProj;

float g_fFar;

TextureCubeArray g_DiffuseTextureArray;

struct VS_IN
{
    float3 vPosition : POSITION;
    float3 vNormal : NORMAL;
    float3 vTexcoord : TEXCOORD0;
    
    float3 vBlockPosition : BLOCKPOSITION; // slot1
    nointerpolation uint BlockTextureIndex : BLOCKTEXTUREINDEX;
};

struct VS_OUT
{
    float4 vPosition : SV_Position;
    float3 vNormal : NORMAL;
    float3 vTexcoord : TEXCOORD0;
    float4 vWorldPos : TEXCOORD1;
    float4 vProjPos : TEXCOORD2;
    nointerpolation uint BlockTextureIndex : BLOCKTEXTUREINDEX;
};

struct VS_OUT_SHADOW
{
    float4 vPosition : SV_POSITION;
    float4 vProjPos : TEXCOORD0;
};
struct VS_OUT_BLUR
{
    float4 vPosition : SV_Position;
    float3 vTexcoord : TEXCOORD0;
    nointerpolation uint BlockTextureIndex : BLOCKTEXTUREINDEX;
};


VS_OUT VS_MAIN(VS_IN In)
{
    VS_OUT Out;
    
    In.vPosition.x += In.vBlockPosition.x;
    In.vPosition.y += In.vBlockPosition.y;
    In.vPosition.z += In.vBlockPosition.z;
    
    matrix matWV, matWVP;
    matWV = mul(g_matWorld, g_matView);
    matWVP = mul(matWV, g_matProj);
    
    Out.vPosition = mul(vector(In.vPosition, 1.f), matWVP);
    Out.vNormal = normalize(mul(vector(In.vNormal, 0.f), g_matWorld)).xyz;
    Out.vTexcoord = In.vTexcoord;
    Out.vWorldPos = mul(vector(In.vPosition, 1.f), g_matWorld);
    Out.vProjPos = Out.vPosition;
    Out.BlockTextureIndex = In.BlockTextureIndex;
    
    return Out;
}

VS_OUT_BLUR VS_MAIN_BLUR(VS_IN In)
{
    VS_OUT_BLUR Out;
    
    In.vPosition.x += In.vBlockPosition.x;
    In.vPosition.y += In.vBlockPosition.y;
    In.vPosition.z += In.vBlockPosition.z;
    
    matrix matWV, matWVP;
    matWV = mul(g_matWorld, g_matView);
    matWVP = mul(matWV, g_matProj);
    
    Out.vPosition = mul(vector(In.vPosition, 1.f), matWVP);
    Out.vTexcoord = In.vTexcoord;
    Out.BlockTextureIndex = In.BlockTextureIndex;
    
    return Out;
}

VS_OUT_SHADOW VS_MAIN_SHADOW(VS_IN In)
{
    VS_OUT_SHADOW Out;
    
    In.vPosition.x += In.vBlockPosition.x;
    In.vPosition.y += In.vBlockPosition.y;
    In.vPosition.z += In.vBlockPosition.z;
    
    matrix matWV, matWVP;
    matWV = mul(g_matWorld, g_matView);
    matWVP = mul(matWV, g_matProj);
    
    Out.vPosition = mul(vector(In.vPosition, 1.f), matWVP);
    Out.vProjPos = Out.vPosition;

    return Out;
}

struct PS_IN
{
    float4 vPosition : SV_Position;
    float3 vNormal : NORMAL;
    float3 vTexcoord : TEXCOORD0;
    float4 vWorldPos : TEXCOORD1;
    float4 vProjPos : TEXCOORD2;
    nointerpolation uint BlockTextureIndex : BLOCKTEXTUREINDEX;
};
struct PS_IN_BLUR
{
    float4 vPosition : SV_Position;
    float3 vTexcoord : TEXCOORD0;
    nointerpolation uint BlockTextureIndex : BLOCKTEXTUREINDEX;
};

struct PS_OUT
{
    float4 vDiffuse : SV_TARGET0;
    float4 vNormal : SV_TARGET1;
    float4 vDepth : SV_TARGET2;
};

struct PS_IN_SHADOW
{
    float4 vPosition : SV_POSITION;
    float4 vProjPos : TEXCOORD0;
};
struct PS_OUT_SHADOW
{
    float4 vShadowLightDepth : SV_TARGET0;
};
struct PS_OUT_BLUR
{
    float4 vBlurColor : SV_TARGET0;
};

PS_OUT PS_MAIN(PS_IN In)
{
    PS_OUT Out;

    vector vMtrlDiffuse = g_DiffuseTextureArray.Sample(DefaultSampler, float4(In.vTexcoord, In.BlockTextureIndex));
    if (vMtrlDiffuse.a < 0.4f)
    {
        discard;
    }

    Out.vDiffuse = vMtrlDiffuse;
    

    Out.vNormal = float4(In.vNormal * 0.5f + 0.5f, 0.f);
    Out.vDepth = float4(In.vProjPos.z / In.vProjPos.w, In.vProjPos.w / g_fFar, 0.0f, 1.0f);
    return Out;
}
PS_OUT_BLUR PS_MAIN_BLUR(PS_IN_BLUR In)
{
    PS_OUT_BLUR Out;
    
    switch (In.BlockTextureIndex)
    {
        case 11: // lava
        case 50: // torch
        case 51: // fire
        case 89: // glowstone
        case 91: // jackolantern
            break;
        default:
            discard;
            break;
    }
    
    vector vMtrlDiffuse = g_DiffuseTextureArray.Sample(DefaultSampler, float4(In.vTexcoord, In.BlockTextureIndex));
    if (vMtrlDiffuse.a < 0.4f)
    {
        discard;
    }

    Out.vBlurColor = saturate(vMtrlDiffuse);
    
    return Out;
}

PS_OUT_SHADOW PS_MAIN_SHADOW(PS_IN_SHADOW In)
{
    PS_OUT_SHADOW Out = (PS_OUT_SHADOW) 0;
    
    Out.vShadowLightDepth.x = In.vProjPos.w / g_fFar;
    
    return Out;
}

technique11 CubeTechnique11
{
    pass Default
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
    pass BlurPass
    {
        SetRasterizerState(RS_Default);
        SetDepthStencilState(DSS_Default, 0);
        SetBlendState(BS_Blend, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);
        VertexShader = compile vs_5_0 VS_MAIN_BLUR();
        GeometryShader = NULL;
        PixelShader = compile ps_5_0 PS_MAIN_BLUR();
    }
 
}
