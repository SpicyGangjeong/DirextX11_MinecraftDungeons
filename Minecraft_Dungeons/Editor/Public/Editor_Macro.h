#pragma once
namespace Editor {

#ifndef __TEXT
#define __TEXT(quote) L##quote
#endif // !__TEXT
#ifndef TEXT
#define TEXT(quote) __TEXT(quote)
#endif // !TEXT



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

#define LAYER_FLOOR			TEXT("Layer_Floor")
#define LAYER_WALL			TEXT("Layer_Wall")
#define LAYER_CUBE			TEXT("Layer_Cube")
#define LAYER_EDITOR_CAMERA TEXT("Layer_Editor_Camera")
#define LAYER_BACKGROUND	TEXT("Layer_BackGround")
#define LAYER_MARKER		TEXT("Layer_Marker")
#define LAYER_PLAYER		TEXT("Layer_Player")
#define LAYER_CAMERA		TEXT("Layer_Camera")
#define LAYER_MONSTER		TEXT("Layer_Monster")
#define LAYER_UI			TEXT("Layer_UI")
#define LAYER_EFFECT		TEXT("Layer_Effect")
#define LAYER_HITBOX		TEXT("Layer_HitBox")
#define LAYER_CHUNK			TEXT("Layer_Chunk")
#define LAYER_DOT			TEXT("Layer_Dot")
#define LAYER_CELL			TEXT("Layer_Cell")
#define LAYER_TRIGGER		TEXT("Layer_Trigger")


#pragma endregion
#pragma region MACRO_TEXTURE

#define TEXTURE_CUBE		TEXT("Texture_Cube")

#pragma endregion
#pragma region MACRO_EXTRA

#define INVEN_SIZE			70
#define MODEL_CNT			22

	// 바뀌면 Client도 수정해줘야함
#define EFFECT_MESH_CNT		42		//EffectViewer.h->m_szMeshPaths, CalcPreTransform
#define EFFECT_VARIATION	43		//Information.h->m_szEffectVariation
#define EFFECT_GROUP_VARIATION 17	//SkillStudio.h->m_szSkillNames, SkillStudio.cpp->CreateEffect
#define PARTICLE_VARIATION 2		// Information.h->m_szParticleVariation, ParticleViewer.h
#define PARTICLE_FUNC_VARIATION  3

#pragma endregion
}