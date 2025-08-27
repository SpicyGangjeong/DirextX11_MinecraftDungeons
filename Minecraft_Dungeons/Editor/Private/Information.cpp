#include "pch.h"
#include "Information.h"

IMPLEMENT_SINGLETON(CInformation)

#pragma push_macro("new")
#undef new
#include "./nLohmann/json.hpp"
#pragma pop_macro("new")

struct JsonLoadResult {
	nlohmann::json j;
	bool ok = false;
	size_t byte = 0;       // 오류 바이트 오프셋
	int line = 0, col = 0; // 오류 라인/컬럼(추정)
	string message;
};


CInformation::CInformation()
{
}

void CInformation::DecodeJson_Level(_string strPath)
{
	ifstream file(strPath.c_str(), ios::in);

	if (!file.is_open())
	{
		assert(false);
	}


	nlohmann::json j;
	file >> j;

    JsonLoadResult R{};
    ifstream ifs(strPath, ios::binary);
    if (!ifs) { R.message = "파일 열기 실패"; return /*R*/; }

    string text((istreambuf_iterator<char>(ifs)), istreambuf_iterator<char>());

    // UTF-8 BOM 제거
    if (text.size() >= 3 &&
        (unsigned char)text[0] == 0xEF && (unsigned char)text[1] == 0xBB && (unsigned char)text[2] == 0xBF) {
        text.erase(0, 3);
    }

    try {
         //allow_exceptions=true, ignore_comments=true  ⇒ 주석 허용
        R.j = nlohmann::json::parse(text, /*cb*/nullptr, /*allow_exceptions*/true, /*ignore_comments*/true);
        R.ok = true;
        return /*R*/;
    }
    catch (const nlohmann::json::parse_error& e) {
        R.ok = false;
        R.byte = e.byte;
        //tie(R.line, R.col) = ByteToLineCol(text, e.byte);
        //R.message = e.what();

        //// 디버깅: 주변 60자 스니펫 찍어보세요.
        //auto hint = SnippetAround(text, e.byte);
        //// 예: printf/로그: R.message, R.line, R.col, hint
        return; //R;
    }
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
