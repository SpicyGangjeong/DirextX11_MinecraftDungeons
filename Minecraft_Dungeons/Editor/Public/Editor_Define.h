#pragma once

#include <process.h>
#include "../Default/framework.h"


#pragma push_macro("new")
#undef new
#include "./nLohmann/json.hpp"
#pragma pop_macro("new")

#include "wincrypt.h"
#include "Editor_Macro.h"
#include "Editor_Struct.h"
#include "./ZLib/zlib.h"



namespace Editor
{
	const unsigned int			g_iWinSizeX = 1280;
	const unsigned int			g_iWinSizeY = 720;

	enum class LEVEL { STATIC, LOADING, BACKUP, LOGO, MAP, OBJECT, COMBINED, EFFECT, END };

	//충돌 오브젝트 그룹
	enum class COLLIDABLEOBJECT { PLAYER, MONSTER, HOSTILE_HITBOX, ALLY_HITBOX, NEUTRAL_HITBOX, ENVIRIONMENT, NPC, ITEM, END };

	enum class LEVELPATH { LOBY, GAMEPLAY, WOODS, TOWER, VALTAN, END }; // Level_Editor의 문자열 순서와 일치해야함 주의
	enum class SAVEKIND { WALL = 1, BOUNDS = 2, MARKER = 4, PREFAB = 8, END };
	enum class MONSTER_DESC {
		SKELECTON,
		ZOMBIE,
		VALTAN,
		MOBSPAWNER,
		REDSTONEMONSTROSITY,
	};
		//case 0:
		//	hr = GenerateProps();
		//	break;
		//case 1:
		//	hr = GeneratePlayer();
		//	break;
		//case 2:
		//	hr = GenerateMonsters();
		//	break;
		//case 3:
		//	hr = GeneratePortal();
		//	break;
		//case 4:
		//	hr = GenerateCamera();
		//	break;
}

using namespace Editor;

extern HINSTANCE g_hInstance;
extern HWND g_hWnd;
