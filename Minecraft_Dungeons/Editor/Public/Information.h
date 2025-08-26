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

	const char* const	m_szModelPaths[5] = {
			"../Bin/Resources/Models/Player/player.fbx",
			"../Bin/Resources/Models/AssassinArmor/AssassinArmor.fbx",
			"../Bin/Resources/Models/Fiona/Fiona.fbx",
			"../Bin/Resources/Models/Box/Box.fbx",
			"../Bin/Resources/Models/Coral_Blue/Coral_Blue.fbx"
	};
	const char* const	m_szModelKeys[5] = {
			"Desc_Player",
			"Desc_AssassinArmor",
			"Desc_Fiona",
			"Desc_Box",
			"Desc_Coral_Blue"
	};
	const MODEL	m_eModelTypes[5] = {
			MODEL::ANIM,
			MODEL::NONANIM,
			MODEL::ANIM,
			MODEL::NONANIM,
			MODEL::NONANIM
	};

	const char* const m_szLevelPaths[1] = {
		"../Bin/Resources/Decode/lovika/levels/"
	};
	const char* const m_szObjectGroupPaths[1] = {
		"../Bin/Resources/Decode/lovika/objectgroups/"
	};
	const char* const m_szResourcePackPaths[1] = {
		"../Bin/Resources/Decode/resourcepacks/"
	};


public:
	void DecodeJson_Level(_string strPath);
	void DecodeJson_ObjectGroups(_string strPath);
	void DecodeJson_Blocks(_string strPath);
	void MakeTexture_Blocks();

private:
	void WriteBMP_Height(_string& strHeight);
	void ParseBlocks(_string& value);
	vector<uint8_t> DecodeBlocks12_X_Z_Y(const string& b64);
	vector<uint8_t> Base64Decode_WinCrypt(const string& b64);
	vector<uint8_t> ZlibInflate(const vector<uint8_t>& in);
	vector<uint8_t> SaveHeightMapBMP32_ForTerrain(const vector<uint8_t>& in);


};


NS_END