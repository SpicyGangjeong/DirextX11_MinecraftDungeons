#pragma once

#include "Client_Define.h"
#include "State_Player.h"

NS_BEGIN(Client)

class CState_Player_RageSpear final : public CState_Player
{
public:
	typedef struct tagState_Player_RageSpear_Desc : public CState_Player::STATE_PLAYER_DESC {

	}State_Player_RageSpear_DESC;
private:
	CState_Player_RageSpear(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Player_RageSpear() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	HRESULT Exit() override;

private:
	_bool m_bAttackable = true;
private:
	virtual void Key_Input()override;
	void Create_RageSpearHitBox(_uint iKeyFrame);
	void Create_Effect();
	HRESULT Initialize(void* pArg) override;

public:
	static CState_Player_RageSpear* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END