#pragma once

#include <process.h>
#include "../Default/framework.h"
#include "Client_Enum.h"
#include "Client_Macro.h"

namespace Client
{
	class CInfoInstance;
	const unsigned int			g_iWinSizeX = 1280;
	const unsigned int			g_iWinSizeY = 720;

	typedef struct tagClientLevel_Desc {
		vector<class CMarker*>*			pMarkers = { nullptr };
		vector<class CChunk*>*			pChunks = { nullptr };
		vector<class CTriggerBox*>*		pTriggerBox = { nullptr };
	}CLIENT_LEVEL_DESC;
}

using namespace Client;

extern HINSTANCE g_hInstance;
extern HWND g_hWnd;

#ifdef _DEBUG
extern float g_fTimeMult;
#endif // _DEBUG
