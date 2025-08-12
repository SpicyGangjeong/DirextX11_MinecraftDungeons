#pragma once

#include <process.h>
#include "../Default/framework.h"
#include "Client_Macro.h"

namespace Client
{
	const unsigned int			g_iWinSizeX = 1280;
	const unsigned int			g_iWinSizeY = 720;

	enum class LEVEL { STATIC, LOADING, BACKUP, EDITOR, LOGO, LOBY, GAMEPLAY, WOODS, TOWER, VALTAN, END };

	//충돌 오브젝트 그룹
	enum class COLLIDABLEOBJECT { PLAYER, MONSTER, HOSTILE_HITBOX, ALLY_HITBOX, NEUTRAL_HITBOX, ENVIRIONMENT, NPC, ITEM, END };
	enum class STAT { POWER, AGILITY, INTELLIGENT, MAXHP, HP, ARMOR, SPEED, RAGE, END};

}

using namespace Client;

extern HINSTANCE g_hInstance;
extern HWND g_hWnd;
