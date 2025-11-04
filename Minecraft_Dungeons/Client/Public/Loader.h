#pragma once

#include "Client_Define.h"
#include "Base.h"

/* 1. 다음 레벨에 대한 자원을 로드한다. */

NS_BEGIN(Engine)
class CGameInstance;
NS_END

NS_BEGIN(Client)
class CMarker;
class CChunk;
class CTriggerBox;

class CLoader final : public CBase
{
private:
	CLoader(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CLoader() = default;

public:
	HRESULT Loading();
	void Output();

public:
	_bool isFinished() const { return m_isFinished; }
	vector<CMarker*>*		Get_Markers() { return &m_pMarkers; }
	vector<CChunk*>*		Get_Chunks() { return &m_pChunks; }
	vector<CTriggerBox*>*	Get_TriggerBox() { return &m_pTriggerBox; }

private:
	CGameInstance*			m_pGameInstance = { nullptr };
	ID3D11Device*			m_pDevice = { nullptr };
	ID3D11DeviceContext*	m_pContext = { nullptr };
	LEVEL					m_eNextLevelID = { LEVEL::END };

	HANDLE					m_hThread = {};
	CRITICAL_SECTION		m_CriticalSection = {};
	_wstring				m_strMessage = {};
	_bool					m_isFinished = { false };


	vector<CMarker*>		m_pMarkers = {};
	vector<CChunk*>		m_pChunks = {};
	vector<CTriggerBox*>	m_pTriggerBox = {};


private:
	HRESULT Initialize(LEVEL eNextLevelID);
	HRESULT Loading_For_Logo();
	HRESULT Loading_For_GamePlay();
	HRESULT Loading_For_Woods();
	HRESULT Loading_For_Restart();
	HRESULT Loading_For_FINAL();
	HRESULT Loading_For_Sounds();


private:
	HRESULT LoadMapInfoAsBianary();
public:
	static CLoader* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eNextLevelID);
	virtual void Free() override;

};

NS_END