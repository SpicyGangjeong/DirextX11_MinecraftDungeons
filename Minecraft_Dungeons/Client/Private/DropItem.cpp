#include "pch.h"
#include "DropItem.h"
#include "InfoInstance.h"
#include "GameInstance.h"

CDropItem::CDropItem(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CDropItem::CDropItem(const CDropItem& rhs)
	: CGameObject(rhs)
{
}

HRESULT CDropItem::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CDropItem::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components(pArg)))
		return E_FAIL;

	return S_OK;
}

void CDropItem::Priority_Update(_float fTimeDelta)
{
}

void CDropItem::Update(_float fTimeDelta)
{
	//m_fAccumultatedDuration += fTimeDelta;
	//if (m_fMaxDuration <= m_fAccumultatedDuration) {
	//	m_bDead = true;
	//}
	//if (0.65f > (m_fAccumultatedDuration / m_fMaxDuration)) {
	//	_vector momentum = m_pTransformCom->Get_Speed() * XMLoadFloat3(&m_vDeltaDirection);
	//	m_pTransformCom->AccumulateMomentum(momentum);
	//}
	//else {
	//	_vector momentum = XMVectorSet(0.f, -0.05f, 0.f, 0.f);
	//	m_pTransformCom->AccumulateMomentum(momentum);
	//}

	//// 여기다 이동로직
	//m_pTransformCom->Set_State(STATE::POSITION, m_pTransformCom->Get_EstimatedPositionByMomentum());
	m_pColliderCom->Update(m_pTransformCom->Get_XMWorldMatrix());
}

void CDropItem::Late_Update(_float fTimeDelta)
{

	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
	m_pGameInstance->Add_ColliderGroup(ENUM_CLASS(COLLIDABLEOBJECT::ITEM), m_pColliderCom);
}

HRESULT CDropItem::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;


	_uint		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (size_t i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_Material((_uint)i, m_pShaderCom, "g_DiffuseTexture", 1, 0))) {
			return E_FAIL;
		}
		if (FAILED(m_pShaderCom->Begin(1))) {
			return E_FAIL;
		}

		if (FAILED(m_pModelCom->Render((_uint)i))) {
			return E_FAIL;
		}
	}


	return S_OK;
}
void CDropItem::OnCollision(CGameObject* pOther)
{
	_uint iCollisionID = pOther->GetCollisionID();
	if (iCollisionID == ENUM_CLASS(COLLIDABLEOBJECT::PLAYER)) {
		m_bDead = true;
	}
}
void CDropItem::OnHit(CGameObject* pOther, CGameObject* pCaller)
{
}


HRESULT CDropItem::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC TransformDesc = {};
	TransformDesc.fRadius = 20.f;
	TransformDesc.fRotationPerSec = XMConvertToRadians(90.f);
	TransformDesc.fSpeedPerSec = 5.f;

	if (FAILED(__super::Ready_Components(&TransformDesc))) {
		return E_FAIL;
	}
	/* Com_Model */
	if (FAILED(Add_Component<CModel>(g_iStaticLevel,
		&m_pModelCom,
		m_pGameInstance->Find_Model_Desc(TEXT("Desc_Emerald"))))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>(g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(FX_MESH)))) {
		return E_FAIL;
	}
	DROPITEM_DESC* pDesc = static_cast<DROPITEM_DESC*>(pArg);
	m_iItemCode = pDesc->iItemCode;
	m_vDeltaDirection = pDesc->vDeltaDirection;
	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&(*pDesc).vInitialPos), 1.f));
	{
		if (FAILED(Add_Component<CNavigation>(g_iStaticLevel, &m_pNavigationCom, &pDesc->Desc))) {
			return E_FAIL;
		}
	}
	{
		CBounding_Sphere::BOUNDING_SPHERE_DESC Desc{};
		Desc.eType = COLLIDER::SPHERE;
		Desc.fRadius = 0.3f;
		Desc.vCenter = { 0.f, 0.f, 0.f };
		if (FAILED(Add_Component<CCollider>(g_iStaticLevel, &m_pColliderCom, &Desc))) {
			return E_FAIL;
		}
	}

	return S_OK;
}

HRESULT CDropItem::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matView", m_pGameInstance->Get_Transform_Float4x4(D3DTS::VIEW)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matProj", m_pGameInstance->Get_Transform_Float4x4(D3DTS::PROJ)))) {
		return E_FAIL;
	}
	return S_OK;
}

CDropItem* CDropItem::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CDropItem* pInstance = new CDropItem(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CDropItem");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CDropItem::Clone(void* pArg, CGameObject* pOwner)
{
	CDropItem* pInstance = new CDropItem(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CDropItem");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CDropItem::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pColliderCom);
	SAFE_RELEASE(m_pNavigationCom);
	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CDropItem::Describe_Entity()
{
}
