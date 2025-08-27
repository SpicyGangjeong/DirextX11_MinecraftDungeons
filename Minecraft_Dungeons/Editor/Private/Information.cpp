#include "pch.h"
#include "Information.h"

IMPLEMENT_SINGLETON(CInformation)


CInformation::CInformation()
{
}

void CInformation::DecodeJson_Level(_string strPath)
{
	JsonLoadResult R = LoadJsonFile(strPath);

	LevelMember jsonLevel = {};
	jsonLevel.strId			= R.j[m_szLevelMember[0]];
	jsonLevel.Resourcepack	= R.j[m_szLevelMember[1]];
	jsonLevel.Objectgroups	= R.j[m_szLevelMember[2]];
	jsonLevel.Objectives	= R.j[m_szLevelMember[3]];
	jsonLevel.Stretches		= R.j[m_szLevelMember[4]];
	jsonLevel.Mobgroups		= R.j[m_szLevelMember[5]];
	jsonLevel.Props			= R.j[m_szLevelMember[6]];
	jsonLevel.Tiles			= R.j[m_szLevelMember[7]];
	jsonLevel.Propgroups	= R.j[m_szLevelMember[8]];
	jsonLevel.Tilegroups	= R.j[m_szLevelMember[9]];
	jsonLevel.Challenges	= R.j[m_szLevelMember[10]];
	jsonLevel.Dungeons		= R.j[m_szLevelMember[11]];

	m_PathObjectGroupMember = {};
	for (size_t i = 0; i < jsonLevel.Objectgroups.size(); ++i) {
		for (auto group : jsonLevel.Objectgroups) {
			if (group.is_string()) {
				m_PathObjectGroupMember.emplace(m_szObjectGroupPaths[0] + group.get<string>());
			}
		}
	}
	for (_string strPath : m_PathObjectGroupMember) {
		DecodeJson_ObjectGroups(strPath + ".json");
	}

	return;
}

void CInformation::DecodeJson_ObjectGroups(_string strPath)
{
	JsonLoadResult R = LoadJsonFile(strPath);
	nlohmann::basic_json<> objs = R.j["objects"];
	for (nlohmann::basic_json<> member : objs) {
		ObjectGroupMember ObjectGroup = {};

		ObjectGroup.strId			 = member[m_szObjectGroupMember[0]];

		if (member[m_szObjectGroupMember[1]].is_string()) { ObjectGroup.ubyteBlocks			= DecompressZLibString(member[m_szObjectGroupMember[1]]); }
		if (member[m_szObjectGroupMember[2]].is_string()) { ObjectGroup.ubyteBoundaries		= DecompressZLibString(member[m_szObjectGroupMember[2]]); }
		if (member[m_szObjectGroupMember[3]].is_string()) { ObjectGroup.ubyteWalkableplane	= DecompressZLibString(member[m_szObjectGroupMember[3]]); }
		if (member[m_szObjectGroupMember[4]].is_string()) { ObjectGroup.ubyteHeightplane	= DecompressZLibString(member[m_szObjectGroupMember[4]]); }
		if (member[m_szObjectGroupMember[5]].is_string()) { ObjectGroup.ubyteRegionplane	= DecompressZLibString(member[m_szObjectGroupMember[5]]); }
		if (member[m_szObjectGroupMember[6]].is_string()) { ObjectGroup.ubyteRegionyplane	= DecompressZLibString(member[m_szObjectGroupMember[6]]); }

		member[m_szObjectGroupMember[7]].get_to<int>(ObjectGroup.Pos);
		member[m_szObjectGroupMember[8]].get_to<int>(ObjectGroup.Size);

		ObjectGroup.Y				 = member[m_szObjectGroupMember[9]];
		ObjectGroup.Doors			 = member[m_szObjectGroupMember[10]];
		ObjectGroup.Isleaky			 = member[m_szObjectGroupMember[11]];
		ObjectGroup.Locked			 = member[m_szObjectGroupMember[12]];
		ObjectGroup.Regions			 = member[m_szObjectGroupMember[13]];
		ObjectGroup.Tags			 = member[m_szObjectGroupMember[14]];

		m_ObjectGroupMember.emplace(ObjectGroup.strId, ObjectGroup);
	}
	
	return;
}

void CInformation::DecodeJson_Blocks(_string strPath)
{
}

JsonLoadResult CInformation::LoadJsonFile(_string strPath)
{
	JsonLoadResult R{};
	ifstream ifs(strPath, ios::binary);
	if (!ifs) { R.message = "파일 열기 실패"; return R; }

	string text((istreambuf_iterator<char>(ifs)), istreambuf_iterator<char>());

	if (text.size() >= 3 &&
		(unsigned char)text[0] == 0xEF && (unsigned char)text[1] == 0xBB && (unsigned char)text[2] == 0xBF) {
		text.erase(0, 3);
	}

	R.j = nlohmann::json::parse(text, nullptr, true, true);
	R.ok = true;

	return R;
}

void CInformation::ParseBlocks(_string& value)
{
}

vector<_ubyte> CInformation::DecompressZLibString(const string& b64)
{
	return ZlibInflate(Base64Decode_WinCrypt(b64));
}

vector<_ubyte> CInformation::Base64Decode_WinCrypt(const string& b64)
{
	DWORD outLen = 0;
	// 길이 받고
	if (!CryptStringToBinaryA(
		b64.c_str(),
		static_cast<DWORD>(b64.size()),
		CRYPT_STRING_BASE64_ANY,
		nullptr, &outLen, nullptr, nullptr)) {
		DWORD err = GetLastError();
		throw runtime_error("CryptStringToBinaryA length query failed");
	}
	// 값 받고 ㅇㅇ
	vector<_ubyte> out(outLen);
	if (!CryptStringToBinaryA(b64.c_str(), static_cast<DWORD>(b64.size()), CRYPT_STRING_BASE64_ANY, out.data(), &outLen, nullptr, nullptr)) {
		throw runtime_error("CryptStringToBinaryA decode failed");
	}
	out.resize(outLen);
	return out;
}

vector<_ubyte> CInformation::ZlibInflate(const vector<_ubyte>& in)
{
	z_stream zs{};
	zs.next_in = const_cast<Bytef*>(reinterpret_cast<const Bytef*>(in.data()));
	zs.avail_in = (uInt)in.size();

	if (inflateInit(&zs) != Z_OK) {
		throw runtime_error("inflateInit failed");
	}

	vector<_ubyte> out;
	const size_t CHUNK = 64 * 1024;
	int ret = Z_OK;

	do {
		size_t prev = out.size();
		out.resize(prev + CHUNK);
		zs.next_out = reinterpret_cast<Bytef*>(out.data() + prev);
		zs.avail_out = (uInt)CHUNK;

		ret = inflate(&zs, Z_NO_FLUSH);
		if (ret != Z_OK && ret != Z_STREAM_END && ret != Z_BUF_ERROR) {
			inflateEnd(&zs);
			throw runtime_error("inflate failed");
		}
		out.resize(prev + (CHUNK - zs.avail_out));
	} while (ret != Z_STREAM_END);

	inflateEnd(&zs);
	return out;
}
