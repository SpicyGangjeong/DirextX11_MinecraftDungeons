#pragma once
#include "Base.h"

NS_BEGIN(Engine)

class CCamera_Manager final : public CBase
{
private:
	CCamera_Manager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CCamera_Manager() = default;

public:
	HRESULT Update(_float fTimeDelta);
	
private:
	ID3D11Device* m_pDevice = { nullptr };
	ID3D11DeviceContext* m_pContext = { nullptr };
	class CGameInstance* m_pGameInstance = { nullptr };
public:
	virtual HRESULT Initialize();

public:
	static CCamera_Manager* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void Free()override;
};

NS_END