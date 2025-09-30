#pragma once

#include "Client_Define.h"
#include "State_ShadowClone.h"

NS_BEGIN(Client)

class CState_ShadowClone_Idle final : public CState_ShadowClone
{
public:
	typedef struct tagState_ShadowClone_Idle_Desc : public CState_ShadowClone::State_ShadowClone_DESC {
		function<void()> funcIdleBehavior = { nullptr };
	}State_ShadowClone_Idle_DESC;
private:
	CState_ShadowClone_Idle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_ShadowClone_Idle() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	HRESULT Exit() override;

private:
	function<void()>	m_funcIdleBehavior = { nullptr };
	HRESULT Initialize(void* pArg) override;

public:
	static CState_ShadowClone_Idle* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;

};

NS_END