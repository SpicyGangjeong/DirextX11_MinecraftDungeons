#pragma once

#include "Client_Define.h"
#include "State_Skeleton.h"

NS_BEGIN(Client)

class CState_Skeleton_Idle final : public CState_Skeleton
{
public:
	typedef struct tagState_Skeleton_Idle_Desc : public CState_Skeleton::State_Skeleton_DESC {

	}State_Skeleton_Idle_DESC;
private:
	CState_Skeleton_Idle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Skeleton_Idle() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	HRESULT Exit() override;

private:
	void	IdleBehavior();
	HRESULT Initialize(void* pArg) override;

public:
	static CState_Skeleton_Idle* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;

};

NS_END