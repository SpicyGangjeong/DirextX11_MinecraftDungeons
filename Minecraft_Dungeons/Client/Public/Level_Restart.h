#pragma once

#include "Client_Define.h"
#include "Level.h"
NS_BEGIN(Engine)
class CCell;
NS_END
NS_BEGIN(Client)
class CMarker;
class CChunk;
class CTriggerBox;


class CLevel_Restart final : public CLevel
{
private:
	CLevel_Restart(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual ~CLevel_Restart() = default;

public:
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	virtual HRESULT Initialize() override;
	HRESULT Initialize(void* pArg);
	HRESULT Ready_Layer_UI(const _wstring& strLayerTag);
private:

public:
	static CLevel_Restart* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID, void* pArg);
	virtual void Free() override;
};

NS_END