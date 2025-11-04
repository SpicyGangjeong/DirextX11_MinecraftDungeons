#pragma once

#include "Client_Define.h"
#include "State_Valtan.h"

NS_BEGIN(Client)

class CState_Valtan_Stackable final : public CState_Valtan
{
public:
	typedef struct tagState_Valtan_Stackable_Desc : public CState_Valtan::STATE_VALTAN_DESC {
		function<_bool(_uint& iCurrentStack, _uint& iAnimIndex, _float fDeltaTime)>	funcAttackBehavior = { nullptr };
		_uint				iMaxStack = { 4 };
	}STATE_VALTAN_STACKABLE_DESC;
private:
	CState_Valtan_Stackable(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Valtan_Stackable() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	void AttackBehavior();
	HRESULT Exit() override;

private:
	function<_bool(_uint& iCurrentStack, _uint& iAnimIndex, _float fDeltaTime)>	m_funcAttackBehavior = { nullptr };
	_uint				m_iCurrentStack = { 4 };
	_uint				m_iMaxStack = { 4 };
	_uint				m_iInitialAnimIndex = {};
private:
	HRESULT Initialize(void* pArg) override;

public:
	static CState_Valtan_Stackable* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;

};

NS_END