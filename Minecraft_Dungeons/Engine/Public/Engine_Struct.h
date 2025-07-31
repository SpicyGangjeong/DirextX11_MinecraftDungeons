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

NS_END