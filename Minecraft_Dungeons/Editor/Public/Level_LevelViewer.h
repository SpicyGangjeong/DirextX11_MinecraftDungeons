#pragma once

#include "Editor_Define.h"
#include "Level.h"
#include "Model.h"

NS_BEGIN(Engine)
class CGameObject;
class CCell;
NS_END

NS_BEGIN(Editor)
class CChunk;
class CTerrain;
class CMarker;
class CNaviDot;
class CChunk_Terrain;



class CLevel_LevelViewer final : public CLevel
{
private:
	CLevel_LevelViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual ~CLevel_LevelViewer() = default;
public:
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;



private:
	_bool					m_bWelcome = { true };
	_bool					m_bMapCreated = { false };

	_uint					m_iCellIndex = { 0 };

	CChunk*					m_pSelectedChunk = { nullptr };
	CTerrain*				m_pTerrain = { nullptr };
	CMarker*				m_pSelectedMarker = { nullptr };
	CNaviDot*				m_pSelectedMainDot = { nullptr };
	deque<CNaviDot*>		m_SelecetedDots = {};
	


	const _char*							m_szLevelName = "underhalls.json";		// Json로더에 의해 불릴 레벨 키
	map<_string, CChunk*>					m_TemplateChunk = {};					// Json 로더에 의해 불러와진 맵
	

	_char									m_szMapName[_MAX_PATH] = "Level_02";	// 저장될 맵 이름
	unordered_map<_int, CMarker*>			m_Markers = {};							// 실제로 저장된, 저장될 마커
	vector<CChunk*>							m_CombinedChunk = {};					// 실제로 저장된, 저장될 맵
	vector<CCell*>							m_pCells = {};							// 현재 맵에 깔려있는 셀
	vector<CNaviDot*>						m_Dots = {};							// 현재 맵에 깔려있는 도트
	vector<CChunk_Terrain*>					m_pGeneratedTerrain = {};				// 바이너리 로더에 의해 불러와진 맵, 도트 피킹가능
	map<_uint, _uint>						m_BlocksSet = {};						// 현재 레벨에 사용된 블럭 <종류, 갯수>를 매핑



private:
	virtual HRESULT Initialize() override;
	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);
	HRESULT Ready_Layer_BackGround(const _wstring& strLayerTag);

	
	void	Ready_Maps();															// Json 로더
	HRESULT Describe_CombinedChunk();												// 현재 저장될, 된 청크
	HRESULT Describe_SelectedChunk();												// 현재 선택된 청크

	
	
	HRESULT Render_Welcome();
	HRESULT Render_CellInfo();
	HRESULT Render_UsedBlockID();
	HRESULT Render_SaveLoadMenu();

	

	bool CreateNewDot(const _float3& vHittedPosition, CNaviDot*& pOut);
	void PlaceDot();
	void ReplaceDot(CNaviDot* pDot);
	void KeyInput();


	vector<CNaviDot*>::iterator Find_Dot(_uint& iIndex, _float3& vHittedPosition);


private:
	HRESULT SaveAsBinary();
	HRESULT LoadAsBinary();

	HRESULT SaveCellsAsBinary();
	HRESULT LoadCellsAsBinary();

	HRESULT SaveDotsAsBinary();
	HRESULT LoadDotsAsBinary();

public:
	static CLevel_LevelViewer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual void Free() override;
};

NS_END