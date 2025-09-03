
matrix g_matWorld, g_matView, g_matProj;

Texture2DArray g_DiffuseTextureArray;


sampler DefaultSampler = sampler_state
{
    Filter = MIN_MAG_MIP_LINEAR;
    
};

struct VS_IN
{
    float3 vPosition : POSITION;
    float3 vNoraml : NORMAL;
    float3 vTangent : TANGENT;
    float2 vTexCoord : TEXCOORD0;
    
    float3 INSTANCEPOSITION : INSTANCEPOSITION; // slot1
    nointerpolation uint INSTANCETEXTUREINDEX : INSTANCETEXTUREINDEX;
};

struct VS_OUT
{
    float4 vPosition : SV_Position;
    float2 vTexCoord : TEXCOORD0;
    nointerpolation uint INSTANCETEXTUREINDEX : INSTANCETEXTUREINDEX;
};

VS_OUT VS_MAIN(VS_IN In)
{
    VS_OUT Out;
    
    In.vPosition.x += In.INSTANCEPOSITION.x;
    In.vPosition.y += In.INSTANCEPOSITION.y;
    In.vPosition.z += In.INSTANCEPOSITION.z;
    
    matrix matWV, matWVP;
    matWV = mul(g_matWorld, g_matView);
    matWVP = mul(matWV, g_matProj);
    
    Out.vPosition = mul(vector(In.vPosition, 1.f), matWVP);
    Out.vTexCoord = In.vTexCoord;
    Out.INSTANCETEXTUREINDEX = In.INSTANCETEXTUREINDEX;
    
    return Out;
}

struct PS_IN
{
    float4 vPosition : SV_Position;
    float2 vTexCoord : TEXCOORD0;
    nointerpolation uint INSTANCETEXTUREINDEX : INSTANCETEXTUREINDEX;
};

struct PS_OUT
{
    float4 vColor : SV_Target0;
};

PS_OUT PS_MAIN(PS_IN In)
{
    PS_OUT Out;
    
    Out.vColor = g_DiffuseTextureArray.Sample(DefaultSampler, float3(In.vTexCoord, In.INSTANCETEXTUREINDEX));
    
    clip(Out.vColor.a - 0.01f);
    
    return Out;
}

technique11 PosTexTechnique11
{
    pass PosTexPass
    {
        VertexShader = compile vs_5_0 VS_MAIN();
        PixelShader = compile ps_5_0 PS_MAIN();
    }
 
}
