#pragma once

#include "Editor_Define.h"
#include "Level.h"
#include "Model.h"

NS_BEGIN(Engine)
class CGameObject;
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

	map<_uint, _uint> m_BlocksSet = {};
	class CChunk* m_pSelectedChunk = { nullptr };
	class CMarker* m_pTemplateMarker = { nullptr };
	class CMarker* m_pSelectedMarker = { nullptr };
	vector<_string> m_strTemplateChunks = {};
	_string m_strSelectedChunk = "";
	_char m_szMapPath[_MAX_PATH] = "../Bin/Resources/Maps/Decompressed.txt";
	_char m_szHeightMapPath[_MAX_PATH] = "../Bin/Resources/Maps/Decompressed.txt";
	_char m_szPath[_MAX_PATH] = "../Bin/Resources/Models/Fiona/Fiona.fbx";
	const _char* m_szLevelName = "spidercave.json";
	_char m_szLevelSavePath[_MAX_PATH] = "../Bin/Resources/Maps/Level_03.bin";
	_string item_Log = "LOG\n";

	class CNaviDot* m_pSelectedMainDot = { nullptr };
	deque<class CNaviDot*> m_SelecetedDots = {};
	vector<class CNaviDot*> m_vDotPos = {};
	vector<class CChunk_Block*> m_pGeneratedBlocks = {};
	vector<class CChunk_Terrain*> m_pGeneratedTerrain = {};


	map<_string, class CChunk*> m_TemplateChunk = {};

	vector<class CChunk*> m_CombinedChunk = {};

private:
	virtual HRESULT Initialize() override;
	HRESULT Ready_Layer_BackGround(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);
	void	Ready_Maps();

	HRESULT Render_Welcome();
	HRESULT Render_Log();
	HRESULT Render_TemplateMarker();
	HRESULT Listup_CombinedMaps();
	void PlaceDot();
	vector<class CNaviDot*>::iterator Find_Dot(_uint& iIndex, _float3& vHittedPosition);
	void KeyInput();
	void ReplaceDot(class CNaviDot* pDot);
	HRESULT Render_UsedBlockID();
	HRESULT Render_CellInfo();
	HRESULT Describe_SelectedChunk();
	HRESULT SaveAsBinary(_string strPath);
	HRESULT LoadAsBinary(_string strPath);

private:

public:
	static CLevel_LevelViewer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual void Free() override;
};

NS_END