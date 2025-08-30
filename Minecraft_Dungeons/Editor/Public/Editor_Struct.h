#pragma once

namespace Editor {

	struct JsonLoadResult {
		nlohmann::json j;
		bool ok = false;
		size_t byte = 0;       // 오류 바이트 오프셋
		int line = 0, col = 0; // 오류 라인/컬럼(추정)
		string message;
	};

	typedef struct tagBlockInfo{
		float				BlockPos[3];
		unsigned char		BlockID;
		unsigned char		BlockRenderSpace;
		list<unsigned char> BlockMasks;

		// CUBE_RIGHT			0
		// CUBE_LEFT			1
		// CUBE_TOP				2
		// CUBE_BOTTOM			3
		// CUBE_FRONT			4
		// CUBE_BACK			5
	}BLOCKINFO;

	struct LevelMember {
		string strId;
		nlohmann::basic_json<> Resourcepack;
		nlohmann::basic_json<> Objectgroups;
		nlohmann::basic_json<> Objectives;
		nlohmann::basic_json<> Stretches;
		nlohmann::basic_json<> Mobgroups;
		nlohmann::basic_json<> Props;
		nlohmann::basic_json<> Tiles;
		nlohmann::basic_json<> Propgroups;
		nlohmann::basic_json<> Tilegroups;
		nlohmann::basic_json<> Challenges;
		nlohmann::basic_json<> Dungeons;
	};

	struct ObjectGroupMember {
		string strId;
		vector<unsigned char> ubyteBlocks;
		vector<unsigned char> ubyteBoundaries;
		vector<unsigned char> ubyteWalkableplane;
		vector<unsigned char> ubyteHeightplane;
		vector<unsigned char> ubyteRegionplane;
		vector<unsigned char> ubyteRegionyplane;

		int Pos[3];
		int Size[3];
		int Y;

		nlohmann::basic_json<> Doors;
		nlohmann::basic_json<> Isleaky;
		nlohmann::basic_json<> Locked;
		nlohmann::basic_json<> Regions;
		nlohmann::basic_json<> Tags;
	};





}