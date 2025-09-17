#include "pch.h"
#include "Hostile.h"
#include "FSM.h"

CHostile::CHostile(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CContainerObject(pDevice, pContext)
{
}

CHostile::CHostile(const CHostile& rhs)
	:CContainerObject(rhs)
{
}

void CHostile::Priority_Update(_float fTimeDelta)
{
	m_pTransformCom->RewindMomentum();
	__super::Priority_Update(fTimeDelta);
}

void CHostile::Update(_float fTimeDelta)
{
	m_fTargetDistance = XMVectorGetZ(Get_TargetDistance());
	__super::Update(fTimeDelta);

}

void CHostile::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CHostile::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CHostile::Initialize(void* pArg)
{
	m_iCollisionID = ENUM_CLASS(COLLIDABLEOBJECT::MONSTER);
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CHostile::Render()
{
	return S_OK;
}

void CHostile::Set_Target(CGameObject* pTarget)
{
	SAFE_RELEASE(m_pTarget);
	m_pTarget = pTarget;
	SAFE_ADDREF(m_pTarget);
}

_vector CHostile::Get_TargetDistance()
{
	XMStoreFloat4(&m_vTargetPos, m_pTarget->Get_Component<CTransform>()->Get_State(STATE::POSITION));
	return XMVector3LengthSq(XMLoadFloat4(&m_vTargetPos) - m_pTransformCom->Get_State(STATE::POSITION));
}

void CHostile::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTarget);
}

void CHostile::Describe_Entity()
{
}
