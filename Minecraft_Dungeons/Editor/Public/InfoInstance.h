#pragma once

#include "Base.h"

#include "Editor_Define.h"

NS_BEGIN(Editor)

class CInfoInstance final :public CBase
{
	DECLARE_SINGLETON(CInfoInstance)
private:
	CInfoInstance();
	virtual ~CInfoInstance() = default;
public:
#pragma region MODELs
	const char* const	m_szModelPaths[MODEL_CNT] = {
		/* 00 */	"../Bin/Resources/Models/Player/player.fbx",
		/* 01 */	"../Bin/Resources/Models/AssassinArmor/AssassinArmor.fbx",
		/* 02 */	"../Bin/Resources/Models/Fiona/Fiona.fbx",
		/* 03 */	"../Bin/Resources/Models/Box/Box.fbx",
		/* 04 */	"../Bin/Resources/Models/VIAPET/VIAPET.fbx",
		/* 05 */	"../Bin/Resources/Models/Reaper/Reaper.fbx",
		/* 06 */	"../Bin/Resources/Models/Coral_Blue/Coral_Blue.fbx",
		/* 07 */	"../Bin/Resources/Models/Valtan/Valtan.fbx",
		/* 08 */	"../Bin/Resources/Models/Dagger/dagger.fbx",
		/* 09 */	"../Bin/Resources/Models/Reaper_Dagger/Reaper_Dagger.fbx",
		/* 10 */	"../Bin/Resources/Models/RedStoneMonstrosity/RedStoneMonstrosity.fbx",
		/* 11 */	"../Bin/Resources/Models/TNTBox/TNTBox.fbx",
		/* 12 */	"../Bin/Resources/Models/Bat/Bat.fbx",
		/* 13 */	"../Bin/Resources/Models/Skeleton/Skeleton.fbx",
		/* 14 */	"../Bin/Resources/Models/Bow/Bow.fbx",
		/* 15 */	"../Bin/Resources/Models/Valtan_Weapon/Valtan_Weapon.fbx",
		/* 16 */	"../Bin/Resources/Models/Chess_Rook_Statue/Chess_Rook_Statue.fbx",
		/* 17 */	"../Bin/Resources/Models/Zombie/Zombie.fbx",
		/* 18 */	"../Bin/Resources/Models/MobSpawner/MobSpawner.fbx",
		/* 19 */	"../Bin/Resources/Models/Arrow/Arrow.fbx",
		/* 20 */	"../Bin/Resources/Models/Emerald/Emerald.fbx",
		/* 21 */	"../Bin/Resources/Models/SkySphere/fm_d_sphere_001.fbx",
		/* 22 */	"../Bin/Resources/Models/FirePillar/FirePillar.fbx",
		/* 23 */	"../Bin/Resources/Models/FireMesh/SM_FireBlock.fbx",
		/* 24 */	"../Bin/Resources/Models/FireMesh/SM_FireBlockDeluxe.fbx",
	};
	const char* const	m_szModelKeys[MODEL_CNT] = {
		/* 00 */		"Desc_Player",
		/* 01 */		"Desc_AssassinArmor",
		/* 02 */		"Desc_Fiona",
		/* 03 */		"Desc_Box",
		/* 04 */		"Desc_VIAPET",
		/* 05 */		"Desc_Reaper",
		/* 06 */		"Desc_Coral_Blue",
		/* 07 */		"Desc_Valtan",
		/* 08 */		"Desc_Dagger",
		/* 09 */		"Desc_Reaper_Dagger",
		/* 10 */		"Desc_RedStoneMonstosity",
		/* 11 */		"Desc_TNTBox",
		/* 12 */		"Desc_Bat",
		/* 13 */		"Desc_Skeleton",
		/* 14 */		"Desc_Bow",
		/* 15 */		"Desc_Valtan_Weapon",
		/* 16 */		"Desc_Chess_Rook_Statue",
		/* 17 */		"Desc_Zombie",
		/* 18 */		"Desc_MobSpawner",
		/* 19 */		"Desc_Arrow",
		/* 20 */		"Desc_Emerald",
		/* 21 */		"Desc_Sky",
		/* 22 */		"Desc_FirePillar",
		/* 23 */		"Desc_FireBlock",
		/* 24 */		"Desc_FireBlock_Delexe",
	};
	const MODEL	m_eModelTypes[MODEL_CNT] = {
		/* 00 */		MODEL::ANIM,
		/* 01 */		MODEL::NONANIM,
		/* 02 */		MODEL::ANIM,
		/* 03 */		MODEL::NONANIM,
		/* 04 */		MODEL::ANIM,
		/* 05 */		MODEL::ANIM,
		/* 06 */		MODEL::NONANIM,
		/* 07 */		MODEL::ANIM,
		/* 08 */		MODEL::NONANIM,
		/* 09 */		MODEL::NONANIM,
		/* 10 */		MODEL::ANIM,
		/* 11 */		MODEL::NONANIM,
		/* 12 */		MODEL::ANIM,
		/* 13 */		MODEL::ANIM,
		/* 14 */		MODEL::ANIM,
		/* 15 */		MODEL::ANIM,
		/* 16 */		MODEL::NONANIM,
		/* 17 */		MODEL::ANIM,
		/* 18 */		MODEL::ANIM,
		/* 19 */		MODEL::NONANIM,
		/* 20 */		MODEL::NONANIM,
		/* 21 */		MODEL::NONANIM,
		/* 22 */		MODEL::NONANIM,
		/* 23 */		MODEL::NONANIM,
		/* 24 */		MODEL::NONANIM,
	};
	const _uint	m_iModelRootBoneIndex[MODEL_CNT] = {
		/* 00 */		2,
		/* 01 */		0,
		/* 02 */		3,
		/* 03 */		0,
		/* 04 */		16,
		/* 05 */		2,
		/* 06 */		0,
		/* 07 */		2,
		/* 08 */		0,
		/* 09 */		0,
		/* 10 */		2,
		/* 11 */		0,
		/* 12 */		2,
		/* 13 */		2,
		/* 14 */		0,
		/* 15 */		1,
		/* 16 */		0,
		/* 17 */		2,
		/* 18 */		0,
		/* 19 */		0,
		/* 20 */		0,
		/* 21 */		0,
		/* 22 */		0,
		/* 23 */		0,
		/* 24 */		0,
	};

#pragma endregion
#pragma region MAPs
	const char* const m_szObjectGroupPaths[1] = {
		"../Bin/Decode/lovika/objectgroups/"
	};
	const char* const m_szResourcePackPaths[1] = {
		"../Bin/Decode/resourcepacks/"
	};
	const char* const m_szLevelPaths[1] = {
		"../Bin/Decode/lovika/levels/"
	};
	const char* const m_szMapSavePath[1] = {
		"../Bin/Resources/Maps/"
	};

	_char m_szMapName[_MAX_PATH] = "Level_02";	// 저장될 맵 이름

	const char* const	m_szLevelMember[12] = {
		"id",
		"resource-packs",
		"object-groups",
		"objectives",
		"stretches",
		"mob-groups",
		"props",
		"tiles",
		"prop-groups",
		"tile-groups",
		"challenges",
		"dungeons",
	};
	const char* const	m_szObjectGroupMember[15] = {
		"id",
		"blocks",
		"boundaries",
		"walkable-plane",
		"height-plane",
		"region-plane",
		"region-y-plane",
		"pos",
		"size",
		"y",
		"doors",
		"is-leaky",
		"locked",
		"regions",
		"tags"
	};
	const char* const m_szCellAttributes[ENUM_CLASS(CELL_ATTRIBUTE::END)] = {
		"WALKABLE",
		"DROPPABLE",
		"DAMMAGABLE",
	};

#pragma endregion
#pragma region EFFECTs
	const char* const m_szEffectElementsPath = {
		"../Bin/Resources/Effect/Elements/"
	};
	const char* const m_szEffectPath = {
		"../Bin/Resources/Effect/FX/"
	};

	const char* const m_szEffectVariation[EFFECT_VARIATION] = {
		/* 00 */	/* 00 */		"SK_ShadowTrap_Circle_0",
		/* 01 */	/* 01 */		"SK_ShadowTrap_Circle_1",
		/* 02 */	/* 02 */		"SK_ShadowTrap_Dagger",
		/* 03 */	/* 03 */		"SK_ShadowTrap_Dash",
		/* 04 */	/* 04 */		"SK_GlowingBrand_Stamp",
		/* 05 */	/* 05 */		"SK_GlowingBrand_Lightning0",
		/* 06 */	/* 06 */		"SK_GlowingBrand_Lightning1",
		/* 07 */	/* 07 */		"SK_GlowingBrand_Lightning2",
		/* 08 */	/* 08 */		"SK_GlowingBrand_Circle",
		/* 09 */	/* 09 */		"SK_GlowingBrand_Smoke",
		/* 10 */	/* 10 */		"SK_Nightmare_Dagger",
		/* 11 */	/* 11 */		"SK_DanceofFury_Trail",
		/* 12 */	/* 12 */		"SK_DanceofFury_Sphere",
		/* 13 */	/* 13 */		"SK_DanceofFury_Trace",
		/* 14 */	/* 14 */		"SK_RageSpear_Wave",
		/* 15 */	/* 15 */		"SK_RageSpear_Screw0",
		/* 16 */	/* 16 */		"SK_RageSpear_Spark",
		/* 17 */	/* 17 */		"SK_SilentSmasher_Trail",
		/* 18 */	/* 18 */		"SK_SilentSmasher_Screw",
		/* 19 */	/* 19 */		"SK_SilentSmasher_Crack",
		/* 20 */	/* 20 */		"SK_EclipseCadenza_Curtain",
		/* 21 */	/* 21 */		"SK_EclipseCadenza_Moon",
		/* 22 */	/* 22 */		"SK_EclipseCadenza_Circle",
		/* 23 */	/* 23 */		"SK_EclipseCadenza_Ring",
		/* 24 */	/* 24 */		"SK_EclipseCadenza_Statue",
		/* 25 */	/* 25 */		"SK_ShadowDot_Trail",
		/* 26 */	/* 26 */		"SK_ShadowDot_Trail_Inner",
		/* 27 */	/* 27 */		"SK_TNT_Cube",
		/* 28 */	/* 28 */		"SK_TNT_Sphere",
		/* 29 */	/* 29 */		"MN_Valtan_Spin_Trail",
		/* 30 */	/* 30 */		"MN_Valtan_StrikeField_Circle_0",
		/* 31 */	/* 31 */		"MN_Valtan_StrikeField_Circle_1", // Flamed
		/* 32 */	/* 32 */		"MN_Valtan_StrikeField_Crash",
		/* 33 */	/* 33 */		"EN_Portal",
		/* 34 */	/* 34 */		"EN_ReviveZone_Circle",
		/* 35 */	/* 35 */		"EN_ReviveZone_Ring",
		/* 36 */	/* 36 */		"EN_ReviveZone_Head",
		/* 37 */	/* 37 */		"MN_Valtan_HammerFall_Circle",
		/* 38 */	/* 38 */		"MN_Valtan_HammerFall_Crash",
		/* 39 */	/* 39 */		"MN_Valtan_HammerFall_Hammer",
		/* 40 */	/* 40 */		"MN_Valtan_HammerFall_Ring",
		/* 41 */	/* 41 */		"SK_Razer",
		/* 42 */	/* 42 */		"EN_HealedCircle",
		/* 43 */	/* 43 */		"MN_Valtan_FirePiller_Circle",
		/* 44 */	/* 44 */		"MN_Valtan_FirePiller_Pillar",
	};

#pragma endregion
#pragma region PARTICLEs
	const char* const m_szParticleElementsPath = {
		"../Bin/Resources/Effect/Particle/Elements/"
	};
	const char* const m_szParticlePath = {
		"../Bin/Resources/Effect/Particle/FX/"
	};

	const char* const m_szParticleVariation[PARTICLE_VARIATION] = {
		/* 00 */	/* 00 */		"BUFF_Fire",
		/* 01 */	/* 01 */		"BUFF_Heal",
		/* 02 */	/* 02 */		"MN_MobSpawner_Particle",
		/* 03 */	/* 03 */		"MN_Zombie_Attacked",
		/* 04 */	/* 04 */		"MN_SKeleton_Attacked",
		/* 05 */	/* 05 */		"SK_Player_Attacked",
		/* 06 */	/* 06 */		"MN_Valtan_BackBoneGas",
		/* 07 */	/* 07 */		"MN_Valtan_BackBoneLight",
		/* 08 */	/* 08 */		"MN_Valtan_FirePillar",
		/* 09 */	/* 09 */		"SK_TNT_Gas",
	};
#pragma endregion
	set<_string> m_PathObjectGroupMember;
	set<_string> m_TilesMember;
	map<_string , ObjectGroupMember> m_ObjectGroupMember;

#ifdef _DEBUG
	_int m_iDebug = 8;
#endif

public:
	void DecodeJson_Level(_string strPath);
	void LimitJson_Tiles();
	void DecodeJson_ObjectGroups(_string strPath);
	void Parse_Blocks(ObjectGroupMember& in, vector<BLOCKINFO>& vOut);

private:
	JsonLoadResult LoadJsonFile(_string strPath);
	void ParseBlocks(_string& value);
	vector<_ubyte> DecompressZLibString(const string& b64);
	vector<_ubyte> Base64Decode_WinCrypt(const string& b64);
	vector<_ubyte> ZlibInflate(const vector<_ubyte>& in);

private:
	vector<_string> m_pObjectGroup = { };
	vector<_string> m_pSelectedObjectGroup = { };


};


NS_END