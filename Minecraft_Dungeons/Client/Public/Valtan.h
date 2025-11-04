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
	class CPlayer*							m_pPlayer = { nullptr };		
	class CFSMPart*							m_pFSMPart = { nullptr };
	class CBody_Valtan*						m_pBodyPart = { nullptr };
	class CWeapon_Valtan*					m_pWeaponPart = { nullptr };
	class CBody_CapturePart*				m_pWeaponCapturePart = { nullptr };
	class CBody_CapturePart*				m_pBodyCapturePart = { nullptr };
	class CCamPosition_Cinematic*			m_pCamPosition_Cinematic_FollowPart = { nullptr };
	class CCamPosition_Cinematic*			m_pCamPosition_Player_FollowPart = { nullptr };
	class CCamPosition_Valtan*				m_pCamPosition_TopDown_LookPart = { nullptr };
	class CValtanHPPannel*					m_pHPPannel = { nullptr };
	class CAttack_TrailObject*				m_pTrail_AttSpin = { nullptr };
	class CCamera*							m_pCinematic_Camera= { nullptr };
	class CCamera*							m_pBoss_Camera= { nullptr };
	unordered_map<size_t, class CState*>	m_pStates = {};

	CCollider*								m_pColliderCom = { nullptr };
	CModel*									m_pModel = { nullptr };
	_float2									m_fWeaponCaptureInterval = { 0.f, FLT_MAX };
	_bool									m_bSkillConductor = { false };
	_bool									m_bSkillSoundConductor = { false };

	_float2									m_vPatternInterval = { 0.f, 3.f };
	_float2									m_vBodyCaptureInterval = { 0.f, 1.5f };
	_float2									m_vCamBoundingInterval = { 0.f, 0.16f };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Bind_ShaderResources() override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();
	HRESULT Ready_SubParts();
	void	Ready_States();
	virtual void Dead()override;
	virtual void Dammage()override;

	/* Behaviors */
	void	BindBossCamera(_float fTimeDelta);
	void	IdleBehavior(_float fTimeDelta);
	_bool	TackleBehavior(_uint& iCurrentStack, _uint& iAnimIndex, _float fDeltaTime);
	_bool	GazeAttackBehavior(_uint& iCurrentStack, _uint& iAnimIndex);
	_bool	SpinBehavior(_uint& iCurrentStack, _uint& iAnimIndex, _float fDeltaTime);
	_bool	AttackSpinBehavior(_uint& iCurrentStack, _uint& iAnimIndex, _float fDeltaTime);
	_bool	FinalStartBehavior(_uint& iCurrentStack, _uint& iAnimIndex);

	/* Effects */
	void	Create_EffectSpin(_float fAnimTime);
	void	Create_EffectStrike(_fvector vDir, _float fScale);
	void	Create_EffectHammerFall();
	void	Create_EffectFirePillar();

	/* ETC_Act */
	void	Bind_Player();
	void	Create_WeaponTrail();
	void	Push_TrailMatrix();
	void	GazeTarget();
	void	ApproachToPlayer(_float fDeltaTime);

	/* HitBox */
	void	Create_TackleHitBox();
	void	Create_SpinHitBox();
	void	Create_AttSpinHitBox();
	void	Create_FinalStartHitBox();
	void	Create_SpreadHitBox(_fvector vDir, _float fScale);

public:
	static CValtan* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END