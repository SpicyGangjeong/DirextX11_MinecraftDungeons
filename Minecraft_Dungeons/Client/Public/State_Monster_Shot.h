#pragma once

#include "Client_Define.h"
#include "State_Monster_Basic.h"

NS_BEGIN(Client)

class CState_Monster_Attack final : public CState_Monster_Basic
{
public:
	typedef struct tagState_Monster_Attack_Desc : public CState_Monster_Basic::STATE_MONSTER_BASIC_DESC {
		function<void()>	funcAttackBehavior = { nullptr };
	}STATE_MONSTER_ATTACK_DESC;
private:
	CState_Monster_Attack(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Monster_Attack() = default;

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
	static CState_Monster_Attack* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;

};

NS_END