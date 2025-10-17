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

	enum class LEVEL { STATIC, LOADING, BACKUP, LOGO, MAP, OBJECT, COMBINED, EFFECT, SKIllSTUDIO, END };
	enum class COLLIDABLEOBJECT { PLAYER, MONSTER, HOSTILE_HITBOX, ALLY_HITBOX, NEUTRAL_HITBOX, ENVIRIONMENT, NPC, ITEM, TRIGGERBOX, REGION, NOCOLLIDE, END };

	enum class LEVELPATH { LOBY, GAMEPLAY, WOODS, TOWER, VALTAN, END }; // Level_Editor의 문자열 순서와 일치해야함 주의
	enum class SAVEKIND { WALL = 1, BOUNDS = 2, MARKER = 4, PREFAB = 8, END };
	enum class MONSTER_DESC {
		SKELECTON,
		ZOMBIE,
		VALTAN,
		MOBSPAWNER,
		REDSTONEMONSTROSITY,
	};


	enum class SHADER_PASS_ANIM { DEFAULT, NOCULL, END };
	enum class SHADER_PASS_CUBE { DEFAULT, END };
	enum class SHADER_PASS_MESH { DEFAULT, NOCULL, CUBE, ALPHABLEND, EFFECT_MASKING, EFFECT_DIFFUSE, EFFECT_MASKING_CULL, EFFECT_DIFFUSE_CULL, EFFECT_MASKING_DISOLVE, EFFECT_DIFFUSE_DISOLVE, EFFECT_MASKING_DISOLVE_CULL, EFFECT_DIFFUSE_DISOLVE_CULL, END };
	enum class SHADER_PASS_NORTEX { DEFAULT, TERRAIN, END };
	enum class SHADER_PASS_POSPARTICLE { EXPLOSION, END };
	enum class SHADER_PASS_POSTEX { DEFAULT, SCISSOR, UI, UVMOVE, END };
}

using namespace Editor;

extern HINSTANCE g_hInstance;
extern HWND g_hWnd;
extern float g_fTimeMult;
