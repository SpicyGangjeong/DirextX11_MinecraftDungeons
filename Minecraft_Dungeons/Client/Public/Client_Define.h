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

}

using namespace Client;

extern HINSTANCE g_hInstance;
extern HWND g_hWnd;
