#pragma once

#include "Client_Define.h"
#include "State_Valtan.h"

NS_BEGIN(Client)

class CState_Valtan_Strike final : public CState_Valtan
{
public:
	typedef struct tagState_Valtan_Strike_Desc : public CState_Valtan::STATE_VALTAN_DESC {
		function<void()>	funcAttackBehavior = { nullptr };
	}State_Valtan_Strike_DESC;
private:
	CState_Valtan_Strike(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Valtan_Strike() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	void AttackBehavior();
	HRESULT Exit() override;

private:
	function<void()>	m_funcAttackBehavior = { nullptr };
private:
	HRESULT Initialize(void* pArg) override;

public:
	static CState_Valtan_Strike* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;

};

NS_END