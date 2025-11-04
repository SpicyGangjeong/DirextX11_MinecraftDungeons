#include "pch.h"
#include "InfoInstance.h"
#include "Chunk_Block.h"

IMPLEMENT_SINGLETON(CInfoInstance);


CInfoInstance::CInfoInstance()
{
}

void CInfoInstance::DecodeJson_Level(_string strPath)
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
		for (auto& group : jsonLevel.Objectgroups) {
			if (group.is_string()) {
				m_PathObjectGroupMember.emplace(m_szObjectGroupPaths[0] + group.get<string>());
			}
		}
	}
	m_TilesMember = {};
	for (size_t i = 0; i < jsonLevel.Tiles.size(); ++i) {
		for (auto& Tile : jsonLevel.Tiles) {
			if (Tile.is_object()) {
				m_TilesMember.insert(Tile["id"]);
			}
		}
	}
	//for (_string strNames : m_)
	for (_string strPath : m_PathObjectGroupMember) {
		DecodeJson_ObjectGroups(strPath + ".json");
	}

	return;
}

void CInfoInstance::LimitJson_Tiles()
{
}

void CInfoInstance::DecodeJson_ObjectGroups(_string strPath)
{
	JsonLoadResult R = LoadJsonFile(strPath);
	nlohmann::basic_json<> objs = R.j["objects"];
	for (nlohmann::basic_json<> member : objs) {
		ObjectGroupMember ObjectGroup = {};

		ObjectGroup.strId			 = member[m_szObjectGroupMember[0]];
		//if (m_TilesMember.find(ObjectGroup.strId) == m_TilesMember.end()) {
		//	continue;
		//}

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

		m_ObjectGroupMember.emplace(strPath + ObjectGroup.strId, ObjectGroup);
	}
	
	return;
}

void CInfoInstance::Parse_Blocks(ObjectGroupMember& in, vector<BLOCKINFO>& vOut)
{
	DWORD dwNumElements = in.Size[0] * in.Size[1] * in.Size[2];
	vector<BLOCKINFO> vBlockContainer;
	vBlockContainer.resize(dwNumElements);

	// CUBE_RIGHT			0
	// CUBE_LEFT			1
	// CUBE_TOP				2
	// CUBE_BOTTOM			3
	// CUBE_FRONT			4
	// CUBE_BACK			5
	_int DirectionX[6] = { 1,-1,0,0,0,0 };
	_int DirectionY[6] = { 0,0,1,-1,0,0 };
	_int DirectionZ[6] = { 0,0,0,0,1,-1 };
	_float3 vHalfSize = { (_float)(in.Size[0] >> 1),(_float)(in.Size[1] >> 1),(_float)(in.Size[2] >> 1) };
	// BlockID
	// BlockPos
	{
		for (_int iIndexY = 0; iIndexY < in.Size[1]; ++iIndexY) {
			for (_int iIndexZ = 0; iIndexZ < in.Size[2]; ++iIndexZ) {
				for (_int iIndexX = 0; iIndexX < in.Size[0]; ++iIndexX) {
					_int iIndex = iIndexY * (in.Size[0] * in.Size[2]) + iIndexZ * in.Size[0] + iIndexX;


					if (0 == in.ubyteBlocks[iIndex]) {
						continue;
					}
					vBlockContainer[iIndex].BlockID = in.ubyteBlocks[iIndex];
					vBlockContainer[iIndex].BlockPos[0] = (_float)iIndexX - vHalfSize.x;
					vBlockContainer[iIndex].BlockPos[1] = (_float)iIndexY - vHalfSize.y + in.Y;
					vBlockContainer[iIndex].BlockPos[2] = (_float)iIndexZ - vHalfSize.z;
				}
			}
		}
	}

	// BlockRenderSpace
	{
		vector<bool> visited(dwNumElements, false);
		queue<pair<_uint, array<_int, 3>>> qNearBlocks = {}; // ID, Coord
		//제일 끝에 있는 블럭을 고름 ( 전체순회해서 인접 블럭이 공기인걸 넣어버리면, 바닥블럭은 안보이는 지하도 렌더링 하기 때문에 )
		// ( 공기임이 거의 확실한 블럭에서부터 치즈 알고리즘을 써서 블럭의 vUp 방향만 렌더
		{
			// 제일 끝 구석 블럭 좌표
			_int x = in.Size[0] - 1;
			_int y = in.Size[1] - 1;
			_int z = in.Size[2] - 1;
			_uint iIndex = y * (in.Size[0] * in.Size[2]) + z * in.Size[0] + x;
			qNearBlocks.push({ in.ubyteBlocks[iIndex], { x, y, z } });
		}
		while (NOT(qNearBlocks.empty()))
		{
			pair<_uint, array<_int, 3>> PairInfo = qNearBlocks.front(); qNearBlocks.pop();
			_int hash = PairInfo.second[1] * (in.Size[0] * in.Size[2]) + PairInfo.second[2] * in.Size[0] + PairInfo.second[0];
			if (visited[hash]) { // 방문했다면
				continue;
			}
			else { // 방문안했었다면
				visited[hash] = true;
				for (int i = 0; i < 6; ++i) { // 인접블럭 순회
					_int nX = PairInfo.second[0] + DirectionX[i];
					_int nY = PairInfo.second[1] + DirectionY[i];
					_int nZ = PairInfo.second[2] + DirectionZ[i];
					if (nX < 0 || nY < 0 || nZ < 0 || // 경계선을 넘어갔다면
						nX >= in.Size[0] || nY >= in.Size[1] || nZ >= in.Size[2]) {
						continue;
					}
					_uint iIndex = nY * (in.Size[0] * in.Size[2]) + nZ * in.Size[0] + nX;
					_uint neighborID = in.ubyteBlocks[iIndex];
					if (neighborID > 0) {
						// 실체가 있는 블럭
						vBlockContainer[iIndex].BlockRenderSpace |= (1 << i);
						continue;
					}
					else {
						// 공기
						qNearBlocks.push({ neighborID, array<_int,3>{ nX, nY, nZ } });
					}
				}
			}
		}
	}

	// BlockMasks
	// BlockCreate
	for (_int iIndexY = 0; iIndexY < in.Size[1]; ++iIndexY) {
		for (_int iIndexZ = 0; iIndexZ < in.Size[2]; ++iIndexZ) {
			for (_int iIndexX = 0; iIndexX < in.Size[0]; ++iIndexX) {
				_int iIndex = iIndexY * (in.Size[0] * in.Size[2]) + iIndexZ * in.Size[0] + iIndexX;

				if (0 == vBlockContainer[iIndex].BlockID || 
					0 == vBlockContainer[iIndex].BlockRenderSpace) { // 공기블럭과 렌더링 하지 않을 블럭은 객체생성 x
					continue;
				}
				vOut.push_back(vBlockContainer[iIndex]);
			}
		}
	} 

	//size_t iNextIndex = { 0 };
	//for (size_t i = 0; iNextIndex < dwNumElements; ++i) {
	//	unsigned char byte = in.ubyteBlocks[dwNumElements + i];
	//	unsigned char high = (byte >> 4) & 0x0F;
	//	unsigned char low = byte & 0x0F;
	//	m_pBlockMasks[iNextIndex] = high;
	//	m_vInfo[iNextIndex++].BlockMask = high;
	//	m_pBlockMasks[iNextIndex] = low;
	//	m_vInfo[iNextIndex++].BlockMask = low;
	//}

	return;
}

JsonLoadResult CInfoInstance::LoadJsonFile(_string strPath)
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

void CInfoInstance::ParseBlocks(_string& value)
{
}

vector<_ubyte> CInfoInstance::DecompressZLibString(const string& b64)
{
	return ZlibInflate(Base64Decode_WinCrypt(b64));
}

vector<_ubyte> CInfoInstance::Base64Decode_WinCrypt(const string& b64)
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

vector<_ubyte> CInfoInstance::ZlibInflate(const vector<_ubyte>& in)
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
