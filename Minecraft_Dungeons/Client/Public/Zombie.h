#pragma once

#include "Client_Define.h"
#include "Hostile.h"

NS_BEGIN(Engine)
class CFSMPart;
class CNavigation;
class CState;
NS_END

NS_BEGIN(Client)

class CZombie final : public CHostile
{
private:
	CZombie(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CZombie(const CZombie& rhs);
	virtual ~CZombie() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_Blur() override;
	virtual void OnCollision(CGameObject* pOther = nullptr)override;
	virtual void OnHit(CGameObject* pOther, CGameObject* pCaller = nullptr)override;

private:
	unordered_map<size_t, class CState*>	m_pStates = {};
	class CWeapon_Bow*						m_pWeaponBowPart = { nullptr };
	class CFSMPart*							m_pFSMPart = { nullptr };
	class CBody_Zombie*						m_pBodyPart = { nullptr };
	class CHPBoard*							m_pHPBoardPart = { nullptr };

	CCollider*		m_pColliderCom = { nullptr };
	CModel*			m_pModel = { nullptr };

	_uint*			m_pMeshIndex = { nullptr };
	_bool			m_bSkillConductor = { false };
private:
	HRESULT Bind_ShaderResources() override;
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();
	HRESULT Ready_SubParts();
	void	Ready_States();
	void	IdleBehavior();
	void	AttackBehavior();
	void	CreateBiteHitBox();
	virtual void Dead()override;
	virtual void Dammage()override;

public:
	static CZombie* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END