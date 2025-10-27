#pragma once

#include "Client_Define.h"
#include "Hostile.h"

NS_BEGIN(Engine)
class CFSMPart;
class CState;
NS_END

NS_BEGIN(Client)

class CValtan final : public CHostile
{
private:
	CValtan(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CValtan(const CValtan& rhs);
	virtual ~CValtan() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual void OnCollision(CGameObject* pOther = nullptr)override;
	virtual void OnHit(CGameObject* pOther, CGameObject* pCaller = nullptr)override;
private:
	class CFSMPart*							m_pFSMPart = { nullptr };
	class CBody_Valtan*						m_pBodyPart = { nullptr };
	class CWeapon_Valtan*					m_pWeaponPart = { nullptr };
	class CBody_CapturePart*				m_pWeaponCapturePart = { nullptr };
	class CCamPosition_Cinematic*			m_pCamPosition_Cinematic_FollowPart = { nullptr };
	class CCamPosition_Valtan*				m_pCamPosition_TopDown_LookPart = { nullptr };
	class CValtanHPPannel*					m_pHPPannel = { nullptr };
	class CAttack_TrailObject*				m_pTrail_AttSpin = { nullptr };
	unordered_map<size_t, class CState*>	m_pStates = {};

	CCollider*								m_pColliderCom = { nullptr };
	CModel*									m_pModel = { nullptr };
	_float2									m_fWeaponCaptureInterval = { 0.f, FLT_MAX };
	_bool									m_bSkillConductor = { false };
	_uint									m_fTackleTime = { 0 };


private:
	HRESULT Bind_ShaderResources() override;
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();
	HRESULT Ready_SubParts();

	void	IdleBehavior();
	void	GazeTarget();
	void	Ready_States();
	void	TackleBehavior();
	_bool	GazeAttackBehavior(_uint& iCurrentStack, _uint& iAnimIndex);
	void	Create_TackleHitBox();
	_bool	SpinBehavior(_uint& iCurrentStack, _uint& iAnimIndex, _float fDeltaTime);
	_bool	AttackSpinBehavior(_uint& iCurrentStack, _uint& iAnimIndex, _float fDeltaTime);
	void	Create_SpinHitBox();
	void	Create_AttSpinHitBox();
	void	ApproachToPlayer(_float fDeltaTime);
	_bool	FinalStartBehavior(_uint& iCurrentStack, _uint& iAnimIndex);
	void	Create_FinalStartHitBox();
	void	Create_SpreadHitBox(_fvector vDir, _float fScale);
	void	Create_EffectSpin();
	void	Create_WeaponTrail();
	void	Push_TrailMatrix();
	void	Create_EffectStrike(_fvector vDir, _float fScale);
	void	Create_EffectHammerFall();

public:
	static CValtan* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END