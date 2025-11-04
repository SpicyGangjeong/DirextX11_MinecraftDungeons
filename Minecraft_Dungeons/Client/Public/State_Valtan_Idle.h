#pragma once

#include "Client_Define.h"
#include "State_Valtan.h"

NS_BEGIN(Client)

class CState_Valtan_Idle final : public CState_Valtan
{
public:
	typedef struct tagState_Valtan_Idle_Desc : public CState_Valtan::STATE_VALTAN_DESC {
		function<void(_float fTimeDelta)> funcIdleBehavior = { nullptr };
	}State_Valtan_Idle_DESC;
private:
	CState_Valtan_Idle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Valtan_Idle() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	HRESULT Exit() override;

private:
	function<void(_float fTimeDelta)>	m_funcIdleBehavior = { nullptr };
	HRESULT Initialize(void* pArg) override;

public:
	static CState_Valtan_Idle* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;

};

NS_END