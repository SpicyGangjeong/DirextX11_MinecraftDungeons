#pragma once

#include "Client_Define.h"
#include "State_Monster_Basic.h"

NS_BEGIN(Client)

class CState_Monster_Walk final : public CState_Monster_Basic
{
public:
	typedef struct tagState_Skeleton_Walk_Desc : public CState_Monster_Basic::STATE_MONSTER_BASIC_DESC {

	}State_Skeleton_Walk_DESC;
private:
	CState_Monster_Walk(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Monster_Walk() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	HRESULT Exit() override;

private:
	void Move(_float fDeltaTime);
	HRESULT Initialize(void* pArg) override;


public:
	static CState_Monster_Walk* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;

};

NS_END