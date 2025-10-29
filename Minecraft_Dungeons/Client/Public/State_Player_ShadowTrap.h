#pragma once

#include "Client_Define.h"
#include "State_Player.h"

NS_BEGIN(Client)

class CState_Player_ShadowTrap final : public CState_Player
{
public:
	typedef struct tagState_Player_ShadowTrap_Desc : public CState_Player::STATE_PLAYER_DESC {

	}State_Player_ShadowTrap_DESC;
private:
	CState_Player_ShadowTrap(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Player_ShadowTrap() = default;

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
	void Create_ShadowTrapHitBox(_uint iKeyFrame);
	void Create_Effect();
	HRESULT Initialize(void* pArg) override;

public:
	static CState_Player_ShadowTrap* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END