#pragma once

NS_BEGIN(Engine)

typedef struct tagEngineDesc
{
	HINSTANCE			hInstance;
	HWND				hWnd;
	unsigned int		iNumLevels;
	unsigned int		iStaticLevel;
	unsigned int		iBackUpLevel;
	unsigned int		iWinSizeX, iWinSizeY;
	WINMODE				eWindowMode;
}ENGINE_DESC;

typedef struct tagVertexPositionTexcoord {
	XMFLOAT3	vPosition;
	XMFLOAT2	vTexcoord;
}VTXPOSTEX;

NS_END