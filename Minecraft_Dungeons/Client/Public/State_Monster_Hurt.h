#pragma once

#include "Client_Define.h"
#include "State_Monster_Basic.h"

NS_BEGIN(Client)

class CState_Monster_Hurt final : public CState_Monster_Basic
{
public:
	typedef struct tagState_Monster_Hurt_Desc : public CState_Monster_Basic::STATE_MONSTER_BASIC_DESC {

	}STATE_MONSTER_HURT_DESC;
private:
	CState_Monster_Hurt(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Monster_Hurt() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	void HurtBehavior(Engine::_float fDeltaTime);
	HRESULT Exit() override;

private:
	HRESULT Initialize(void* pArg) override;
	_float m_fAccumulatedTime = 0.008f;

public:
	static CState_Monster_Hurt* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;

};

NS_END