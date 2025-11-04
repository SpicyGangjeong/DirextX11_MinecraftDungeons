#pragma once

#include "Client_Define.h"
#include "State_Player.h"

NS_BEGIN(Engine)
class CPartObject;
NS_END

NS_BEGIN(Client)

class CState_Player_Attack final : public CState_Player
{
public:
	typedef struct tagState_Player_Attack_Desc : public CState_Player::STATE_PLAYER_DESC {
		CPartObject* pWeaponPart[3] = {nullptr};
	}STATE_PLAYER_ATTACK_DESC;
private:
	CState_Player_Attack(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	~CState_Player_Attack() = default;

public:
	HRESULT OnAttacked() override;
	HRESULT Await() override;
	HRESULT Enter() override;
	HRESULT Update(_float fDeltaTime) override;
	HRESULT Exit() override;

private:
	_bool	m_bAttackable = { true };
	class CAttack_TrailObject* m_pEffects[3] = { nullptr, nullptr, nullptr };
	CPartObject* m_pWeaponParts[3] = { nullptr };


private:
	virtual void Key_Input()override;
	void Push_EffectMatrix(_int iIndex);
	void Create_AttackHitBox();
	void Create_Effect(_int iIndex);
	void ReleaseEffect(_int iIndex);
	HRESULT Initialize(void* pArg) override;

public:
	static CState_Player_Attack* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END