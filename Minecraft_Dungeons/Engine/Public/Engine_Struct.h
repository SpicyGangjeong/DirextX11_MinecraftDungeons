#pragma once

NS_BEGIN(Engine)

typedef struct tagEngineDesc
{
	HINSTANCE			hInstance;
	HWND				hWnd;
	_uint				iNumLevels;
	_uint				iNumCollidableGroup;
	_uint				iStaticLevel;
	_uint				iBackUpLevel;
	_uint				iWinSizeX, iWinSizeY;
	WINMODE				eWindowMode;
}ENGINE_DESC;


typedef struct tagModelDesc {
	vector<class CMesh*>*		pMeshes = { nullptr };
	vector<class CMaterial*>*	pMaterials = { nullptr };
	vector<class CBone*>*		pBones = { nullptr };
	vector<class CAnimation*>*	pAnimations = { nullptr };
	MODEL						eType = {};
	_float4x4					PreTransformMatrix = {};
	_uint						iRootBoneIndex = {};
}MODEL_DESC;

typedef struct tagLightDesc
{
	LIGHT		eType;
	_float4		vDiffuse;
	_float4		vAmbient;
	_float4		vSpecular;

	_float4		vDirection;
	_float4		vPosition;
	_float		fRange;
}LIGHT_DESC;

typedef struct tagShadowLight
{
	_float4		vEye, vAt;
	_float		fNear, fFar, fFovy, fAspect;
}SHADOW_LIGHT_DESC;


typedef struct tagVertexPosition {
	_float3	vPosition;
	
	static constexpr _uint iNumElements = { 1 };
	static constexpr D3D11_INPUT_ELEMENT_DESC Elements[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

}VTXPOS;

typedef struct tagVertexPositionTexcoord {
	_float3	vPosition;
	_float2	vTexcoord;
	
	static constexpr _uint iNumElements = { 2 };
	static constexpr D3D11_INPUT_ELEMENT_DESC Elements[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

}VTXPOSTEX;

typedef struct tagVertexPositionNormalTexcoord {
	_float3	vPosition;
	_float3	vNormal;
	_float2	vTexcoord;
	
	static constexpr _uint iNumElements = { 3 };
	static constexpr D3D11_INPUT_ELEMENT_DESC Elements[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

}VTXNORTEX;

typedef struct tagVertexMesh
{
	_float3			vPosition;
	_float3			vNormal;
	_float3			vTangent;
	_float3			vBinormal;
	_float2			vTexcoord;

	static constexpr _uint					iNumElements = { 5 };
	static constexpr D3D11_INPUT_ELEMENT_DESC		Elements[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "BINORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 36, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 48, D3D11_INPUT_PER_VERTEX_DATA, 0}
	};
}VTXMESH;

typedef struct tagVertexAnimationMesh
{
	_float3			vPosition;
	_float3			vNormal;
	_float3			vTangent;
	_float3			vBinormal;
	_float2			vTexcoord;

	XMUINT4			vBlendIndex;
	_float4			vBlendWeight;

	static constexpr _uint					iNumElements = { 7 };
	static constexpr D3D11_INPUT_ELEMENT_DESC		Elements[] = {
		{ "POSITION",	0,	DXGI_FORMAT_R32G32B32_FLOAT,	0, 0,	D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "NORMAL",		0,	DXGI_FORMAT_R32G32B32_FLOAT,	0, 12,	D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "TANGENT",	0,	DXGI_FORMAT_R32G32B32_FLOAT,	0, 24,	D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "BINORMAL",	0,	DXGI_FORMAT_R32G32B32_FLOAT,	0, 36,	D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "TEXCOORD",	0,	DXGI_FORMAT_R32G32_FLOAT,		0, 48,	D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "BLENDINDEX", 0,	DXGI_FORMAT_R32G32B32A32_UINT,	0, 56,	D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "BLENDWEIGHT",0,	DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 68,	D3D11_INPUT_PER_VERTEX_DATA, 0}
	};
}VTXANIMMESH;


typedef struct tagVertexBlock
{
	_float3 vPosition;
	_float3 vNormal;
	_float3 vTangent;
	_float3 vTexcoord;

	static constexpr _uint iNumElements = 4;
	static constexpr D3D11_INPUT_ELEMENT_DESC Elements[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,   D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "NORMAL",   0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12,  D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TANGENT",  0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 24,  D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 36,  D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

}VTXBLOCK;

struct tagCHUNKBLOCK
{
	_float3 vBlockPosition;
	_ubyte   fBlockTextureIndex;

	static constexpr _uint iNumElements = 2;
	static constexpr D3D11_INPUT_ELEMENT_DESC Elements[] =
	{
		{ "BLOCKPOSITION",    0, DXGI_FORMAT_R32G32B32_FLOAT, 1, 0,  D3D11_INPUT_PER_INSTANCE_DATA, 1 },
		{ "BLOCKTEXTUREINDEX",0, DXGI_FORMAT_R8_UINT,       1, 12, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
	};
};

typedef struct tagBlockInfo {
	_float				BlockPos[3];
	_ubyte				BlockID;
	_ubyte				BlockRenderSpace;
	_ubyte				BlockMasks[3];
	// CUBE_RIGHT			0
	// CUBE_LEFT			1
	// CUBE_TOP				2
	// CUBE_BOTTOM			3
	// CUBE_FRONT			4
	// CUBE_BACK			5
}BLOCKINFO;

typedef struct tagKeyFrame
{
	_float3		vScale;
	_float4		vRotation;
	_float3		vTranslation;
	_float		fTrackPosition;

}KEYFRAME;

typedef struct tagMarkerDesc {
	_int		iCellIndex = { -1 };

	_float3		vScale = { };
	_float3		vTranslation = { };
	_float3		vRotationDegree = { }; //RPY

	_int		iUnitCode = { 0 };
	_int		iUnitDescribe = { 0 };

	_char		szActiveEventName[_MAX_PATH] = {};
}MARKER_DESC;

typedef struct tagTriggerBox {
	_int		iCellIndex = { -1 };
	_float3		vScale = { 1.f, 1.f, 1.f };
	_float3		vTranslation = { };
	_char		strEventName[_MAX_PATH] = {};
}TRIGGERBOX_DESC;

struct LERPDESC {
	_int iSlot;
	tagKeyFrame tagKeyFrame;
};

typedef struct tagEffectInformationDesc {
	_int		iCurrentShaderPass = { 4 };
	_float4x4	matInitialTransform = { };
	_float		fMaximumTime = { 1.f };
	_float		fAccumulatedTime = { 0.f };
	_float		fDeltaU = { 0.f };
	_float		fDeltaV = { 0.f };
	_float3		vDeltaScale = { 0.f, 0.f, 0.f };
	_float3		vDeltaTranslation = { 0.f, 0.f, 0.f };
	_float3		vDeltaRotation = { 0.f, 0.f, 0.f };
	_bool		bRepeat = { true };
}EFFECT_INFO_DESC;

typedef struct tagEffectResourcesPaths {
	_char	szMeshPath[MAX_PATH] = {};
	_char	szDiffuseTexturePath[MAX_PATH] = {};
	_char	szMaskingTexturePath[MAX_PATH] = {};
}EFFECT_RESOURCES_PATHS;

struct EFFECT_RESOURCES {
	class CMesh* pMesh = { nullptr };
	ID3D11ShaderResourceView* pDiffuseSRV = { nullptr };
	ID3D11ShaderResourceView* pMaskingSRV = { nullptr };
};
	
struct EFFECT_DESC {
	EFFECT_INFO_DESC Info{};
	EFFECT_RESOURCES Resources{};
};

NS_END