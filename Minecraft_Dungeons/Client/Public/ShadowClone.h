#pragma once

#include "Client_Define.h"
#include "ContainerObject.h"

NS_BEGIN(Engine)
class CFSMPart;
class CNavigation;
class CCell;
class CState;
NS_END

NS_BEGIN(Client)

class CShadowClone final : public CContainerObject
{
public:
	typedef struct tagShadowClone_Desc {
		_int					iCurrentCellIndex = { -1 };
		_float4x4				matWorld = {};
		vector<CCell*>*			pCells = { nullptr };
	}ShadowClone_DESC;
private:
	CShadowClone(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CShadowClone(const CShadowClone& rhs);
	virtual ~CShadowClone() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual void OnCollision(CGameObject* pOther = nullptr) override;
	virtual void OnHit(CGameObject* pOther, CGameObject* pCaller = nullptr) override;

private:
	class CBody_Reaper*						m_pBodyReaperPart = { nullptr };
	class CWeapon_Reaper*					m_pWeaponReaperPart = { nullptr };
	class CFSMPart*							m_pFSMPart = { nullptr };
	unordered_map<size_t, class CState*>	m_pStates = {};

private:
	size_t									m_iStateMask = {  };
	STANCE									m_eStance = STANCE::REAPER;
	CCollider*								m_pColliderCom = { nullptr };
	CNavigation*							m_pNavigationCom = { nullptr };
	CModel*									m_pModel = { nullptr };
	class CInfoInstance*					m_pInfoInstance = { nullptr };
	_bool									m_bAttackable = { true };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT			Bind_ShaderResources() override;
	HRESULT			Ready_Components(void* pArg);
	HRESULT			Ready_PartObjects();
	HRESULT			Ready_Subparts();
	void			Get_Dammage(_float fDammage, _bool bCritical);
	void			Ready_States();


	void			LookAtMousePos();
	void			IdleBehavior();
	void			RageSpearBehavior();
	void			DanceOfFuryBehavior();
	void			GlowingBrandBehavior();
	void			SilentSmasherBehavior();
	void			Create_DanceOfFuryHitBox();
	void			Create_GlowingBrandHitBox();
	void			Create_SilentSmasherHitBox();
	void			Create_RageSpearHitBox();

	void			Create_EffectDanceofFury();
	void			Create_EffectGlowingBrand();
	void			Create_EffectSilentSmasher();
	void			Create_EffectRageSpear();
public:
	static CShadowClone* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END