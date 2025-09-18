#pragma once

#include "Base.h"

#include "Editor_Define.h"

NS_BEGIN(Editor)

class CInformation final :public CBase
{
	DECLARE_SINGLETON(CInformation)
private:
	CInformation();
	virtual ~CInformation() = default;
public:
	const char* const	m_szModelPaths[MODEL_CNT] = {
		/*00*/	"../Bin/Resources/Models/Player/player.fbx",
		/*01*/	"../Bin/Resources/Models/AssassinArmor/AssassinArmor.fbx",
		/*02*/	"../Bin/Resources/Models/Fiona/Fiona.fbx",
		/*03*/	"../Bin/Resources/Models/Box/Box.fbx",
		/*04*/	"../Bin/Resources/Models/VIAPET/VIAPET.fbx",
		/*05*/	"../Bin/Resources/Models/Reaper/Reaper.fbx",
		/*06*/	"../Bin/Resources/Models/Coral_Blue/Coral_Blue.fbx",
		/*07*/	"../Bin/Resources/Models/Valtan/Valtan.fbx",
		/*08*/	"../Bin/Resources/Models/Dagger/dagger.fbx",
		/*09*/	"../Bin/Resources/Models/Reaper_Dagger/Reaper_Dagger.fbx",
		/*10*/	"../Bin/Resources/Models/RedStoneMonstrosity/RedStoneMonstrosity.fbx",
		/*11*/	"../Bin/Resources/Models/TNTBox/TNTBox.fbx",
		/*12*/	"../Bin/Resources/Models/Bat/Bat.fbx",
		/*13*/	"../Bin/Resources/Models/Skeleton/Skeleton.fbx",
		/*14*/	"../Bin/Resources/Models/Bow/Bow.fbx",
		/*15*/	"../Bin/Resources/Models/Valtan_Weapon/Valtan_Weapon.fbx",
		/*16*/	"../Bin/Resources/Models/Chess_Rook_Statue/Chess_Rook_Statue.fbx",
		/*17*/	"../Bin/Resources/Models/Zombie/Zombie.fbx",
	};
	const char* const	m_szModelKeys[MODEL_CNT] = {
			"Desc_Player",
			"Desc_AssassinArmor",
			"Desc_Fiona",
			"Desc_Box",
			"Desc_VIAPET",
			"Desc_Reaper",
			"Desc_Coral_Blue",
			"Desc_Valtan",
			"Desc_Dagger",
			"Desc_Reaper_Dagger",
			"Desc_RedStoneMonstosity",
			"Desc_TNTBox",
			"Desc_Bat",
			"Desc_Skeleton",
			"Desc_Bow",
			"Desc_Valtan_Weapon",
			"Desc_Chess_Rook_Statue",
			"Desc_Zombie",
	};
	const MODEL	m_eModelTypes[MODEL_CNT] = {
			MODEL::ANIM,
			MODEL::NONANIM,
			MODEL::ANIM,
			MODEL::NONANIM,
			MODEL::ANIM,
			MODEL::ANIM,
			MODEL::NONANIM,
			MODEL::ANIM,
			MODEL::NONANIM,
			MODEL::NONANIM,
			MODEL::ANIM,
			MODEL::NONANIM,
			MODEL::ANIM,
			MODEL::ANIM,
			MODEL::ANIM,
			MODEL::ANIM,
			MODEL::NONANIM,
			MODEL::ANIM,
	};
	const _uint	m_iModelRootBoneIndex[MODEL_CNT] = {
			0,
			0,
			3,
			0,
			16,
			2,
			0,
			0,
			0,
			0,
			2,
			0,
			2,
			2,
			0,
			1,
			0,
			2,
	};

	const char* const m_szObjectGroupPaths[1] = {
		"../Bin/Resources/Decode/lovika/objectgroups/"
	};
	const char* const m_szResourcePackPaths[1] = {
		"../Bin/Resources/Decode/resourcepacks/"
	};
	const char* const m_szLevelPaths[1] = {
		"../Bin/Resources/Decode/lovika/levels/"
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

	set<_string> m_PathObjectGroupMember;
	set<_string> m_TilesMember;
	map<_string , ObjectGroupMember> m_ObjectGroupMember;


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