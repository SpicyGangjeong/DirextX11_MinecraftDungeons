#include "pch.h"
#include "GameObject.h"
#include "GameInstance.h"

CGameObject::CGameObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: m_pDevice{ pDevice }
	, m_pContext{ pContext }
	, m_pGameInstance{ CGameInstance::GetInstance() }
{
	SAFE_ADDREF(m_pGameInstance);
	SAFE_ADDREF(m_pDevice);
	SAFE_ADDREF(m_pContext);
}

CGameObject::CGameObject(const CGameObject& rhs)
	: m_pDevice ( rhs.m_pDevice )
	, m_pContext ( rhs.m_pContext )
	, m_pGameInstance ( rhs.m_pGameInstance )
	, m_bDead ( rhs.m_bDead )
{
	SAFE_ADDREF(m_pGameInstance);
	SAFE_ADDREF(m_pDevice);
	SAFE_ADDREF(m_pContext);
}

HRESULT CGameObject::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CGameObject::Initialize(void* pArg)
{
	return S_OK;
}

void CGameObject::Compute_Depth()
{
	_vector		vCamPosition = XMLoadFloat4(m_pGameInstance->Get_CamPosition());

	m_fCamDepth = XMVectorGetX(XMVector3LengthSq(vCamPosition - m_pTransformCom->Get_State(STATE::POSITION)));
}

void CGameObject::Priority_Update(_float fTimeDelta)
{
}

void CGameObject::Update(_float fTimeDelta)
{
}

void CGameObject::Late_Update(_float fTimeDelta)
{
}

void CGameObject::OnCollision(CGameObject* pOther)
{
}
void CGameObject::OnHit(CGameObject * pOther, CGameObject* pCaller)
{
}
_vector CGameObject::Get_WorldPosVector()
{
	return m_pTransformCom->Get_State(STATE::POSITION);
}
HRESULT CGameObject::Render()
{
	return S_OK;
}

_float CGameObject::Get_Depth()
{
	return m_fCamDepth;
}

HRESULT CGameObject::Ready_Components(void* pArg)
{
	if (FAILED(Add_Component<CTransform>("Main_CTransform", g_iStaticLevel, (&m_pTransformCom), pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

void CGameObject::Free()
{
	__super::Free();

	for (auto& Pair : m_Components){
		SAFE_RELEASE(Pair.second);
	}

	m_Components.clear();

	SAFE_RELEASE(m_pTransformCom);
	SAFE_RELEASE(m_pGameInstance);
	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);
}
