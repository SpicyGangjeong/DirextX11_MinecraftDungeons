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
	_float2		vSpotAngles;
}LIGHT_DESC;

typedef struct tagShadowLight
{
	_float4		vEye, vAt;
	_float		fWidth, fHeight, fNear, fFar;
}SHADOW_LIGHT_DESC;

typedef struct tagVertexInstance_Model
{
	_float4			vRight;
	_float4			vUp;
	_float4			vLook;
	_float4			vTranslation;

}VTX_INSTANCE_MODEL;

typedef struct tagVertexInstance_Particle
{
	_float4			vRight;
	_float4			vUp;
	_float4			vLook;
	_float4			vTranslation;

	_float2			vLifeTime;
}VTX_INSTANCE_PARTICLE;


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
		{ "BLENDWEIGHT",0,	DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 72,	D3D11_INPUT_PER_VERTEX_DATA, 0}
	};
}VTXANIMMESH;

typedef struct tagVertexPosInstanceParticleDesc
{
	static constexpr unsigned int					iNumElements = { 6 };
	static constexpr D3D11_INPUT_ELEMENT_DESC		Elements[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},

		{ "WORLD", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 0, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
		{ "WORLD", 1, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 16, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
		{ "WORLD", 2, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 32, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
		{ "WORLD", 3, DXGI_FORMAT_R32G32B32A32_FLOAT, 1, 48, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 1, 64, D3D11_INPUT_PER_INSTANCE_DATA, 1 }
	};
}VTX_POS_INSTANCE_PARTICLE;

typedef struct tagVertexBlock
{
	_float3 vPosition;
	_float3 vNormal;
	_float3 vTexcoord;

	static constexpr _uint iNumElements = { 3 };
	static constexpr D3D11_INPUT_ELEMENT_DESC Elements[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,   D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "NORMAL",   0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12,  D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 24,  D3D11_INPUT_PER_VERTEX_DATA, 0 },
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
	_bool		bUVTargetDiffuse = {};
	_bool		bAdditiveDisolve = {};
}EFFECT_INFO_DESC;

typedef struct tagEffectResourcesPaths {
	_char	szMeshPath[MAX_PATH] = {};
	_char	szDiffuseTexturePath[MAX_PATH] = {};
	_char	szMaskingTexturePath[MAX_PATH] = {};
}EFFECT_RESOURCES_PATHS;
typedef struct tagParticleResourcesPaths {
	_char	szDiffuseTexturePath[MAX_PATH] = {};
	_char	szMaskingTexturePath[MAX_PATH] = {};
	_char	szDisolvingTexturePath[MAX_PATH] = {};
}PARTICLE_RESOURCES_PATHS;

struct EFFECT_RESOURCES {
	class CMesh* pMesh = { nullptr };
	ID3D11ShaderResourceView* pDiffuseSRV = { nullptr };
	ID3D11ShaderResourceView* pMaskingSRV = { nullptr };
};
	
struct EFFECT_DESC {
	EFFECT_INFO_DESC Info{};
	EFFECT_RESOURCES Resources{};
};

typedef struct tagParticleInformationDesc {
	/* VIBuffer */
	ID3D11Buffer*				pVB = {};
	_float3*					pVertexPositions = {};
	_uint						iNumVertexBuffers = {};
	_uint						iNumVertices = {};
	_uint						iVertexStride = {};
	D3D11_PRIMITIVE_TOPOLOGY	ePrimitive = {};

	/* VIBuffer_Instance */
	ID3D11Buffer*				pVBInstance = { nullptr };
	D3D11_BUFFER_DESC			InstanceBufferDesc = {};
	D3D11_SUBRESOURCE_DATA		InstanceInitialDesc = {};
	_uint						iInstanceStride = {};
	_uint						iNumInstance = {};
	_uint						iNumIndexPerInstance = {};

	/* VIBuffer_Instance_Point */
	VTX_INSTANCE_PARTICLE*		pInstanceVertices = { nullptr };

	_float3						vPivot = {};
	_float*						pSpeeds = { nullptr };
	_bool						isLoop = { false };

	_float2						vSize = {};
	_float3						vCenter = {};
	_float3						vRange = {};
	_float2						vLifeTime = {  };
	_float2						vSpeed = {  };
	_int						iSelectedFunc = {  };
	_int						iSelectedShaderPassIndex = {  };
}PARTICLE_INFO_DESC;

struct PARTICLE_RESOURCES {
	ID3D11ShaderResourceView* pDiffuseSRV = { nullptr };
	ID3D11ShaderResourceView* pMaskingSRV = { nullptr };
	ID3D11ShaderResourceView* pDisolveSRV = { nullptr };
};

struct PARTICLE_DESC {
	PARTICLE_INFO_DESC Info{};
	PARTICLE_RESOURCES Resources{};
};

NS_END