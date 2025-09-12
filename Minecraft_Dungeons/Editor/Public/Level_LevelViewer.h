#pragma once

#include "Editor_Define.h"
#include "Level.h"
#include "Model.h"

NS_BEGIN(Engine)
class CGameObject;
class CCell;
NS_END

NS_BEGIN(Editor)

class CLevel_LevelViewer final : public CLevel
{
private:
	CLevel_LevelViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual ~CLevel_LevelViewer() = default;

public:
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	_bool		m_bOpenLoadMenu = { false };
	_bool		m_bOpenSaveMenu = { false };
	_bool		m_bWelcome = { true };
	_bool		m_bMapCreated = { false };
	_uint		m_iCellIndex = { 0 };

	map<_uint, _uint> m_BlocksSet = {};
	class CChunk* m_pSelectedChunk = { nullptr };
	class CTerrain* m_pTerrain = { nullptr };
	class CMarker* m_pSelectedMarker = { nullptr };
	vector<_string> m_strTemplateChunks = {};
	_string m_strSelectedChunk = "";
	_char m_szMapPath[_MAX_PATH] = "../Bin/Resources/Maps/Decompressed.txt";
	_char m_szHeightMapPath[_MAX_PATH] = "../Bin/Resources/Maps/Decompressed.txt";
	_char m_szPath[_MAX_PATH] = "../Bin/Resources/Models/Fiona/Fiona.fbx";
	_char m_szMapName[_MAX_PATH] = "Level_02";

	const _char* m_szLevelName = "underhalls.json";
	_string item_Log = "LOG\n";

	vector<CCell*> m_pCells = {};
	vector<class CNaviDot*> m_Dots = {};
	deque<class CNaviDot*> m_SelecetedDots = {};
	class CNaviDot* m_pSelectedMainDot = { nullptr };

	vector<class CChunk_Block*> m_pGeneratedBlocks = {};
	vector<class CChunk_Terrain*> m_pGeneratedTerrain = {};

	map<_string, class CChunk*> m_TemplateChunk = {};
	unordered_map<_int, class CMarker*> m_Markers = {};

	vector<class CChunk*> m_CombinedChunk = {};

private:
	virtual HRESULT Initialize() override;
	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);
	HRESULT Ready_Layer_BackGround(const _wstring& strLayerTag);
	void	Ready_Maps();

	HRESULT Render_Log();
	HRESULT Render_Welcome();
	HRESULT Render_CellInfo();
	HRESULT Render_UsedBlockID();
	HRESULT Render_SaveLoadMenu();

	void PlaceDot();
	bool CreateNewDot(const _float3& vHittedPosition, CNaviDot*& pOut);
	void ReplaceDot(class CNaviDot* pDot);
	void KeyInput();
	vector<class CNaviDot*>::iterator Find_Dot(_uint& iIndex, _float3& vHittedPosition);

	HRESULT Describe_CombinedChunk();
	HRESULT Describe_SelectedChunk();

	HRESULT SaveAsBinary();
	HRESULT LoadAsBinary();

	HRESULT SaveCellsAsBinary();
	HRESULT LoadCellsAsBinary();

	HRESULT SaveDotsAsBinary();
	HRESULT LoadDotsAsBinary();

private:

public:
	static CLevel_LevelViewer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual void Free() override;
};

NS_END