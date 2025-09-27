#pragma once

NS_BEGIN(Engine)

typedef struct tagEngineDesc
{
	HINSTANCE			hInstance;
	HWND				hWnd;
	_uint iNumLevels;
	_uint iNumCollidableGroup;
	_uint iStaticLevel;
	_uint iBackUpLevel;
	_uint iWinSizeX, iWinSizeY;
	WINMODE				eWindowMode;
}ENGINE_DESC;


typedef struct tagModelDesc {
	vector<class CMesh*>* pMeshes = { nullptr };
	vector<class CMaterial*>* pMaterials = { nullptr };
	vector<class CBone*>* pBones = { nullptr };
	vector<class CAnimation*>* pAnimations = { nullptr };
	MODEL eType = {};
	_float4x4 PreTransformMatrix = {};
	_uint iRootBoneIndex = {};
}MODEL_DESC;

typedef struct tagLightDesc
{
	LIGHT			eType;
	XMFLOAT4		vDiffuse;
	XMFLOAT4		vAmbient;
	XMFLOAT4		vSpecular;

	XMFLOAT4		vDirection;
	XMFLOAT4		vPosition;
	float			fRange;
}LIGHT_DESC;


typedef struct tagVertexPosition {
	XMFLOAT3	vPosition;
	
	static constexpr _uint iNumElements = { 1 };
	static constexpr D3D11_INPUT_ELEMENT_DESC Elements[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

}VTXPOS;

typedef struct tagVertexPositionTexcoord {
	XMFLOAT3	vPosition;
	XMFLOAT2	vTexcoord;
	
	static constexpr _uint iNumElements = { 2 };
	static constexpr D3D11_INPUT_ELEMENT_DESC Elements[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

}VTXPOSTEX;

typedef struct tagVertexPositionNormalTexcoord {
	XMFLOAT3	vPosition;
	XMFLOAT3	vNormal;
	XMFLOAT2	vTexcoord;
	
	static constexpr _uint iNumElements = { 3 };
	static constexpr D3D11_INPUT_ELEMENT_DESC Elements[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

}VTXNORTEX;

typedef struct tagVertexMesh
{
	XMFLOAT3			vPosition;
	XMFLOAT3			vNormal;
	XMFLOAT3			vTangent;
	XMFLOAT2			vTexcoord;

	static constexpr unsigned int					iNumElements = { 4 };
	static constexpr D3D11_INPUT_ELEMENT_DESC		Elements[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 36, D3D11_INPUT_PER_VERTEX_DATA, 0}
	};
}VTXMESH;

typedef struct tagVertexAnimationMesh
{
	XMFLOAT3			vPosition;
	XMFLOAT3			vNormal;
	XMFLOAT3			vTangent;
	XMFLOAT2			vTexcoord;

	XMUINT4				vBlendIndex;
	XMFLOAT4			vBlendWeight;

	static constexpr unsigned int					iNumElements = { 6 };
	static constexpr D3D11_INPUT_ELEMENT_DESC		Elements[] = {
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "NORMAL", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "TANGENT", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 36, D3D11_INPUT_PER_VERTEX_DATA, 0},
		{ "BLENDINDEX", 0, DXGI_FORMAT_R32G32B32A32_UINT, 0, 44, D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "BLENDWEIGHT", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 60, D3D11_INPUT_PER_VERTEX_DATA, 0 }
	};
}VTXANIMMESH;


typedef struct tagVertexBlock
{
	XMFLOAT3 vPosition;
	XMFLOAT3 vNormal;
	XMFLOAT3 vTangent;
	XMFLOAT2 vTexcoord;

	static constexpr unsigned int iNumElements = 4;
	static constexpr D3D11_INPUT_ELEMENT_DESC Elements[] =
	{
		{ "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0,   D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "NORMAL",   0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 12,  D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TANGENT",  0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 24,  D3D11_INPUT_PER_VERTEX_DATA, 0 },
		{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT,    0, 36,  D3D11_INPUT_PER_VERTEX_DATA, 0 },
	};

}VTXBLOCK;

struct INSTANCEBLOCK
{
	XMFLOAT3 vInstancePosition;
	_uint    fInstanceTextureIndex;

	static constexpr unsigned int iNumElements = 2;
	static constexpr D3D11_INPUT_ELEMENT_DESC Elements[] =
	{
		{ "INSTANCEPOSITION",    0, DXGI_FORMAT_R32G32B32_FLOAT, 1, 0,  D3D11_INPUT_PER_INSTANCE_DATA, 1 },
		{ "INSTANCETEXTUREINDEX",0, DXGI_FORMAT_R32_UINT,       1, 12, D3D11_INPUT_PER_INSTANCE_DATA, 1 },
	};
};


typedef struct tagBlockInfo {
	float				BlockPos[3];
	unsigned char		BlockID;
	unsigned char		BlockRenderSpace;
	unsigned char		BlockMasks[3];
	// CUBE_RIGHT			0
	// CUBE_LEFT			1
	// CUBE_TOP				2
	// CUBE_BOTTOM			3
	// CUBE_FRONT			4
	// CUBE_BACK			5
}BLOCKINFO;

typedef struct tagKeyFrame
{
	XMFLOAT3		vScale;
	XMFLOAT4		vRotation;
	XMFLOAT3		vTranslation;
	float			fTrackPosition;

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


	

NS_END