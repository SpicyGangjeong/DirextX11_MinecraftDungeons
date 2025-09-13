#pragma once

#include "Client_Define.h"
#include "Level.h"

NS_BEGIN(Client)
class CMarker;
class CChunk;


class CLevel_GamePlay final : public CLevel
{
public:
	typedef struct tagLevelGamePlay_Desc : public CLevel::LEVEL_DESC {
		vector<CMarker*> pMarkers = { nullptr };
		vector<CChunk*> pChunks = { nullptr };
	}LEVELGAMEPLAY_DESC;
private:
	CLevel_GamePlay(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual ~CLevel_GamePlay() = default;

public:
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	HRESULT Initialize(void* pArg);
	virtual HRESULT Initialize() override;
	HRESULT Ready_Lights();
	HRESULT Ready_Layer_Player(const _wstring& strLayerTag);
	HRESULT Ready_Layer_UI(const _wstring& strLayerTag);
	HRESULT Ready_Layer_BackGround(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Monster(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Effect(const _wstring& strLayerTag);

private:
	vector<CMarker*>	m_pMarkers = { nullptr };
	vector<CChunk*>	m_pChunks = { nullptr };
public:
	static CLevel_GamePlay* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID, void* pArg);
	virtual void Free() override;
};

NS_END