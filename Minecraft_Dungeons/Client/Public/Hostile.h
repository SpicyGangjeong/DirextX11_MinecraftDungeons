#pragma once

#include "Client_Define.h"
#include "ContainerObject.h"

NS_BEGIN(Engine)
class CFSMPart;
class CBuffPart;
NS_END

NS_BEGIN(Client)

class CHostile abstract : public CContainerObject
{
protected:
	CHostile(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CHostile(const CHostile& rhs);
	virtual ~CHostile() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual void Set_Target(CGameObject* pTarget);
	virtual void Get_Dammage(_float fDamage, _bool bCritical);

protected:
	_int					m_iMaxHp = 1000;
	_int					m_iHp	= 1000;
	size_t					m_iStateMask = {  };
	CGameObject*			m_pTarget = {};
	_float					m_fTargetDistance = { 100.f };
	_float					m_fObstacleRadius = { 0.35f };
	_float					m_fDelayedTime = { 0.f };
	_float4					m_vTargetPos = {};
	_float2					m_vMoveDistance = { 0.f, 1.f };

	CNavigation*			m_pNavigationCom = { nullptr };
	CBuffPart*				m_pBuffPart = { nullptr };
	class CInfoInstance*	m_pInfoInstance = { nullptr };


	class CEffectGroup_Flamed* m_pFlameEffect = { nullptr };
protected:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT			Ready_PartObjects();
	_float			ProccessMomentum(CFSMPart* pFSMPart, _float fTimeDelta);
	void			DropItem();
	virtual void	Dead()PURE;
	virtual void	Dammage()PURE;
public:
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END