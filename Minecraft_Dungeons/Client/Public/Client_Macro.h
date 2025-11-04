#pragma once
namespace Client {

#ifndef __TEXT
#define __TEXT(quote) L##quote
#endif // !__TEXT
#ifndef TEXT
#define TEXT(quote) __TEXT(quote)
#endif // !TEXT
	

#pragma region AVOID_MAGIC_NUMBER
#define STANCE_INITIAL		STANCE::STEVE
#pragma endregion


#pragma region FX_NAME
#define FX_ANIMMESH			TEXT("FX_ANIMMESH")
#define FX_MESH				TEXT("FX_MESH")
#define FX_POSTEX			TEXT("FX_POSTEX")
#define FX_NORTEX			TEXT("FX_NORTEX")
#define FX_CUBEMESH			TEXT("FX_CUBEMESH")
#define FX_CELL				TEXT("FX_CELL")
#define FX_DEFERRED			TEXT("FX_DEFFERED")
#define FX_PARTICLE			TEXT("FX_PARTICLE")

#pragma endregion

#pragma region MACRO_PROTOTYPE
#define CURRENT_LEVEL	m_pGameInstance->Get_CurrentLevelID()
#define NEXT_LEVEL		m_pGameInstance->Get_NextLevelID()

#pragma endregion
#pragma region OBJECT

#pragma endregion
#pragma region COMPONENT

#pragma endregion
#pragma region MACRO_LAYER
#define LAYER_CUBE			TEXT("Layer_Cube")
#define LAYER_BACKGROUND	TEXT("Layer_BackGround")
#define LAYER_MARKER		TEXT("Layer_Marker")
#define LAYER_PLAYER		TEXT("Layer_Player")
#define LAYER_CAMERA		TEXT("Layer_Camera")
#define LAYER_MONSTER		TEXT("Layer_Monster")
#define LAYER_UI			TEXT("Layer_UI")
#define LAYER_EFFECT		TEXT("Layer_Effect")
#define LAYER_HITBOX		TEXT("Layer_HitBox")
#define LAYER_CHUNK			TEXT("Layer_Chunk")
#define LAYER_CELL			TEXT("Layer_Cell")
#define LAYER_PORTAL		TEXT("Layer_Portal")
#define LAYER_FONT			TEXT("Layer_Font")
#define LAYER_TRIGGER		TEXT("Layer_Trigger")
#define LAYER_PROJECTILE	TEXT("Layer_Projectile")
#define LAYER_REGION		TEXT("Layer_Region")
#define LAYER_ITEM			TEXT("Layer_Item")
#define LAYER_CLONE			TEXT("Layer_Clone")
#define LAYER_PROP			TEXT("Layer_Prop")


#pragma endregion
#pragma region MACRO_TEXTURE

#define TEXTURE_CUBE		TEXT("Texture_Cube")

#pragma endregion
#pragma region MACRO_EXTRA

#define INVEN_SIZE			70
#define SKILL_SIZE			32

//#define EFFECT_MESH_CNT			43
#define EFFECT_VARIATION			45			//InfoInstance.h->m_szEffectVariation
//#define EFFECT_GROUP_VARIATION	18
#define PARTICLE_VARIATION			10			// InfoInstance.h->m_szParticleVariation
#define PARTICLE_FUNC_VARIATION		3
#pragma endregion
}