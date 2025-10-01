#pragma once

#include "Client_Define.h"
#include "State_ShadowClone.h"

NS_BEGIN(Client)

class CState_ShadowClone_Run final : public CState_ShadowClone
{
public:
	typedef struct tagState_Monster_Walk_Desc : public CState_ShadowClone::State_ShadowClone_DESC {
		_float		fMinimumApproacingDistance = {};
	}State_ShadowClone_Run_DESC;
private:
	CState_ShadowClone_Run(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_ShadowClone_Run() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	HRESULT Exit() override;

private:
	_float m_fMinimumApproacingDistance = {};

	_float3 m_vDestination = {};

private:
	void Move(_float fDeltaTime);
	HRESULT Initialize(void* pArg) override;


public:
	static CState_ShadowClone_Run* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;

};

NS_END