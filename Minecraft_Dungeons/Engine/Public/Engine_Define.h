#pragma once


#include "Engine_Macro.h"
#include "Engine_Typedef.h"
#include "Engine_Enum.h"
#include "Engine_Struct.h"
#include "Engine_Function.h"
#include "MyTools.h"

namespace Engine {
	static _uint g_iStaticLevel;
	static _uint g_iBackUpLevel;

	const _uint g_iMaxWidth = 8192 * 2;
	const _uint g_iMaxHeight = 4608 * 2;
}


using namespace Engine;