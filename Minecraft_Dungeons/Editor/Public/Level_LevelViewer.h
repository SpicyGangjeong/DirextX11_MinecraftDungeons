#pragma once

#include "Editor_Define.h"
#include "Level.h"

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
class CTriggerBox;



class CLevel_LevelViewer final : public CLevel
{
private:
	CLevel_LevelViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual ~CLevel_LevelViewer() = default;
public:
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;



private:
	_int					m_iSelectedCell = { INT_MAX };
	_int					m_iCurrentTrigger = { 0 };

	CTerrain*				m_pTerrain = { nullptr };
	CMarker*				m_pSelectedMarker = { nullptr };
	CNaviDot*				m_pSelectedMainDot = { nullptr };
	CChunk_Terrain*			m_pSelectedTerrain = { nullptr };
	CTriggerBox*			m_pSelectedTriggerBox = { nullptr };
	deque<CNaviDot*>		m_SelecetedDots = {};


	unordered_map<_int, CMarker*>			m_Markers = {};							// 실제로 저장된, 저장될 마커
	unordered_map<_int, CTriggerBox*>		m_Triggers = {};							// 실제로 저장된, 저장될 트리거

	vector<CCell*>							m_PlacedCells = {};							// 현재 맵에 깔려있는 셀
	vector<CNaviDot*>						m_Dots = {};							// 현재 맵에 깔려있는 도트
	vector<CChunk_Terrain*>					m_GeneratedTerrain = {};				// 바이너리 로더에 의해 불러와진 맵, 도트 피킹가능
	vector<_string>							m_GeneratedEvents = {};

	MARKER_DESC								m_descMarker = {};
	TRIGGERBOX_DESC							m_descTriggerBox = {};

private:
	virtual HRESULT Initialize() override;
	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);
	HRESULT Ready_Layer_BackGround(const _wstring& strLayerTag);
	void Ready_Lights();

	
	
	HRESULT Render_CellInfo();
	void	Render_Welcome();
	void	Render_TriggerBoxInfo();
	void	Render_MarkerInfo();
	HRESULT Render_SaveLoadMenu();

	

	bool CreateNewDot(const _float3& vHittedPosition, CNaviDot*& pOut);
	void PlaceDot();
	void ReplaceDot(CNaviDot* pDot);
	void ToggleVisibleDot();
	void KeyInput();
	_bool EraseCell(_uint iCellIndex);


	vector<CNaviDot*>::iterator Find_Dot(_uint& iIndex, _float3& vHittedPosition);


private:
	HRESULT LoadAsBinary();

	HRESULT SaveCellsAsBinary();
	HRESULT LoadCellsAsBinary();

	HRESULT SaveDotsAsBinary();
	HRESULT LoadDotsAsBinary();

	HRESULT SaveMarkersAsBinary();
	HRESULT LoadMarkersAsBinary();

	HRESULT SaveTriggerBoxAsBinary();
	HRESULT LoadTriggerBoxAsBinary();

public:
	static CLevel_LevelViewer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual void Free() override;
};

NS_END