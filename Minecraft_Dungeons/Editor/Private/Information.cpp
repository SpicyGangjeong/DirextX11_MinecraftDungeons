#include "pch.h"
#include "Information.h"

IMPLEMENT_SINGLETON(CInformation)

#pragma push_macro("new")
#undef new
#include "./nLohmann/json.hpp"
#pragma pop_macro("new")

struct JsonLoadResult {
	json j;
	bool ok = false;
	size_t byte = 0;       // 오류 바이트 오프셋
	int line = 0, col = 0; // 오류 라인/컬럼(추정)
	std::string message;
};


CInformation::CInformation()
{
}

void CInformation::DecodeJson_Level(_string strPath)
{
	ifstream file(strPath.c_str(), std::ios::in);

	if (!file.is_open())
	{
		assert(false);
	}


	nlohmann::json j;
	file >> j;


}

void CInformation::DecodeJson_ObjectGroups(_string strPath)
{
}

void CInformation::DecodeJson_Blocks(_string strPath)
{
}

void CInformation::MakeTexture_Blocks()
{
}

void CInformation::WriteBMP_Height(_string& strHeight)
{
}

void CInformation::ParseBlocks(_string& value)
{
}

vector<uint8_t> CInformation::DecodeBlocks12_X_Z_Y(const string& b64)
{
	return vector<uint8_t>();
}

vector<uint8_t> CInformation::Base64Decode_WinCrypt(const string& b64)
{
	return vector<uint8_t>();
}

vector<uint8_t> CInformation::ZlibInflate(const vector<uint8_t>& in)
{
	return vector<uint8_t>();
}

vector<uint8_t> CInformation::SaveHeightMapBMP32_ForTerrain(const vector<uint8_t>& in)
{
	return vector<uint8_t>();
}
