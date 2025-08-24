#pragma once

#include "Base.h"

NS_BEGIN(Engine)

class ENGINE_DLL CChunk final : public CBase
{
private:
	CChunk(ID3D11Device * pDevice, ID3D11DeviceContext * pContext);
	virtual ~CChunk() = default;

public:
	_uint	Get_ChunkID() const { return m_iID; }
	_point	Get_ChunkCoord() const { return m_ptChunkCoord; }
	virtual void	Update(_float fTimeDelta);
	void Push_Marker(class CGameObject* pMarker) { m_pMarkers.push_back(pMarker); }
	void Enable_AllMarker();

private:
	class CGameInstance* m_pGameInstance = { nullptr };
	ID3D11Device* m_pDevice = { nullptr };
	ID3D11DeviceContext* m_pContext = { nullptr };
	_uint					m_iID = {};
	_point					m_ptChunkCoord = {};
	_point					m_ptChunkSize;
	class CLevel*			m_pLevel = { nullptr };
	_bool					m_bActive = { false };
	_bool					m_bOnce = { true };
	_bool					m_bCull = { true };

	//DIRECTION_UP		0
	//DIRECTION_DOWN		1
	//DIRECTION_LEFT		2
	//DIRECTION_RIGHT		3
	vector<class CGameObject*>	m_pMarkers = {};
private:
	virtual HRESULT Initialize(_uint eLevelID, _point ptChunkCoord, _point ptChunkSize);

public:
	static CChunk* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, _uint eLevelID, _point ptChunkCoord, _point ptChunkSize = { 64, 64 });
	virtual void Free() override;
};

NS_END