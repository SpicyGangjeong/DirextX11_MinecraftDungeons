
#include "Engine_Shader_Defines.hlsli"

matrix g_matWorld, g_matView, g_matProj;

TextureCubeArray g_DiffuseTextureArray;

vector g_vMtrlAmbient = vector(1.f, 1.f, 1.f, 1.f);
vector g_vMtrlSpecular = vector(1.f, 1.f, 1.f, 1.f);

vector g_vCamPosition;

vector g_vLightDir;
vector g_vLightDiffuse;
vector g_vLightAmbient;
vector g_vLightSpecular;

struct VS_IN
{
    float3 vPosition : POSITION;
    float3 vNormal : NORMAL;
    float3 vTangent : TANGENT;
    float3 vTexCoord : TEXCOORD0;
    
    float3 vBlockPosition : BLOCKPOSITION; // slot1
    nointerpolation uint BlockTextureIndex : BLOCKTEXTUREINDEX;
};

struct VS_OUT
{
    float4 vPosition : SV_Position;
    float4 vNormal : NORMAL;
    float3 vTexCoord : TEXCOORD0;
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
    
    Out.vNormal = normalize(mul(vector(In.vNormal, 0.f), g_matWorld));
    Out.vPosition = mul(vector(In.vPosition, 1.f), matWVP);
    Out.vTexCoord = In.vTexCoord;
    Out.BlockTextureIndex = In.BlockTextureIndex;
    
    return Out;
}

struct PS_IN
{
    float4 vPosition : SV_Position;
    float4 vNormal : NORMAL;
    float3 vTexCoord : TEXCOORD0;
    nointerpolation uint BlockTextureIndex : BLOCKTEXTUREINDEX;
};

struct PS_OUT
{
    float4 vColor : SV_Target0;
};

PS_OUT PS_MAIN(PS_IN In)
{
    PS_OUT Out;
    
    vector vMtrlDiffuse = g_DiffuseTextureArray.Sample(DefaultSampler, float4(In.vTexCoord, In.BlockTextureIndex));
    
    clip(vMtrlDiffuse.a - 0.01f);
    
    float fShade = max(dot(normalize(g_vLightDir) * -1.f, In.vNormal), 0.f);
    
    vector vReflect = normalize(reflect(normalize(g_vLightDir), In.vNormal));
    vector vLook = In.vPosition - g_vCamPosition;
    
    float fSpecular = pow(max(dot(normalize(vLook) * -1.f, vReflect), 0.f), 50.f);
    
    Out.vColor = (g_vLightDiffuse * vMtrlDiffuse) * (fShade + (g_vLightAmbient * g_vMtrlAmbient)) +
        (g_vLightSpecular * g_vMtrlSpecular) * fSpecular;
    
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
