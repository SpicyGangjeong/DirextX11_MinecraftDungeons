#pragma once

#include "Client_Define.h"
#include "State_Valtan.h"

NS_BEGIN(Client)

class CState_Valtan_Run final : public CState_Valtan
{
public:
	typedef struct tagState_Monster_Walk_Desc : public CState_Valtan::STATE_VALTAN_DESC {
		_float		fMinimumApproacingDistance = {};
	}State_Valtan_Run_DESC;
private:
	CState_Valtan_Run(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Valtan_Run() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	HRESULT Exit() override;

private:
	_float m_fMinimumApproacingDistance = {};

private:
	void Move(_float fDeltaTime);
	HRESULT Initialize(void* pArg) override;


public:
	static CState_Valtan_Run* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;

};

NS_END