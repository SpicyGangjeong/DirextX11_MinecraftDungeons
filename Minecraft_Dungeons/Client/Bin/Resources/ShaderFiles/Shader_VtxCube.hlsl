
#include "Engine_Shader_Defines.hlsli"

matrix g_matWorld, g_matView, g_matProj;

float g_fFar;

TextureCubeArray g_DiffuseTextureArray;

struct VS_IN
{
    float3 vPosition : POSITION;
    float3 vNormal : NORMAL;
    float3 vTangent : TANGENT;
    float3 vTexcoord : TEXCOORD0;
    
    float3 vBlockPosition : BLOCKPOSITION; // slot1
    nointerpolation uint BlockTextureIndex : BLOCKTEXTUREINDEX;
};

struct VS_OUT
{
    float4 vPosition : SV_Position;
    float4 vNormal : NORMAL;
    float3 vTexcoord : TEXCOORD0;
    float4 vWorldPos : TEXCOORD1;
    float4 vProjPos : TEXCOORD2;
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
    Out.vNormal = normalize(mul(vector(In.vNormal, 0.f), g_matWorld));
    Out.vTexcoord = In.vTexcoord;
    Out.vWorldPos = mul(vector(In.vPosition, 1.f), g_matWorld);
    Out.vProjPos = Out.vPosition;
    Out.BlockTextureIndex = In.BlockTextureIndex;
    
    return Out;
}

struct PS_IN
{
    float4 vPosition : SV_Position;
    float4 vNormal : NORMAL;
    float3 vTexcoord : TEXCOORD0;
    float4 vWorldPos : TEXCOORD1;
    float4 vProjPos : TEXCOORD2;
    nointerpolation uint BlockTextureIndex : BLOCKTEXTUREINDEX;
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

    vector vMtrlDiffuse = g_DiffuseTextureArray.Sample(DefaultSampler, float4(In.vTexcoord, In.BlockTextureIndex));
    if (vMtrlDiffuse.a < 0.4f)
    {
        discard;
    }
    Out.vDiffuse = vMtrlDiffuse;
    

    Out.vNormal = float4(In.vNormal.xyz * 0.5f + 0.5f, 0.f);
    Out.vDepth = float4(In.vProjPos.z / In.vProjPos.w, In.vProjPos.w / g_fFar, 0.0f, 0.0f);
    return Out;
}

technique11 PosTexTechnique11
{
    pass PosTexPass
    {
        SetRasterizerState(RS_Default);
        SetDepthStencilState(DSS_Default, 0);
        SetBlendState(BS_None, float4(0.f, 0.f, 0.f, 0.f), 0xffffffff);
        VertexShader = compile vs_5_0 VS_MAIN();
        GeometryShader = NULL;
        PixelShader = compile ps_5_0 PS_MAIN();
    }
 
}
