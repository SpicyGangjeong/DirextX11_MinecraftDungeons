#pragma once

#include "Client_Define.h"
#include "State_ShadowClone.h"

NS_BEGIN(Client)

class CState_ShadowClone_Attack final : public CState_ShadowClone
{
public:
	typedef struct tagState_ShadowClone_Attack_Desc : public CState_ShadowClone::State_ShadowClone_DESC {
		function<void()>	funcAttackBehavior = { nullptr };
		function<void()>	funcEffectBehavior = { nullptr };
	}State_ShadowClone_Attack_DESC;
private:
	CState_ShadowClone_Attack(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_ShadowClone_Attack() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	void AttackBehavior();
	HRESULT Exit() override;

private:
	function<void()>	m_funcAttackBehavior = { nullptr };
	function<void()>	m_funcEffectBehavior = { nullptr };
private:
	HRESULT Initialize(void* pArg) override;

public:
	static CState_ShadowClone_Attack* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;

};

NS_END