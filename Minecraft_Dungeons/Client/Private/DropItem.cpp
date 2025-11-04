#include "pch.h"
#include "DropItem.h"
#include "Item.h"
#include "InfoInstance.h"
#include "Layer.h"
#include "Player.h"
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
	if (FAILED(__super::Initialize(pArg))){
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))){
		return E_FAIL;
	}
	m_fMaxDuration = 10.f;
	m_pTarget = m_pGameInstance->Get_Layer(CURRENT_LEVEL, LAYER_PLAYER)->Get_Object<CPlayer>();

	_uint iSound = SOUND::SD_KIND::EMERALD_BURSTOUTPING00 + m_pGameInstance->Random_Int(0, 3);
	m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, false);


	return S_OK;
}

void CDropItem::Priority_Update(_float fTimeDelta)
{
	m_pTransformCom->RewindMomentum();
}

void CDropItem::Update(_float fTimeDelta)
{
	if (m_fMinimumWaitTime <= 0){
		m_fAccumultatedDuration += fTimeDelta;
		Get_Momentum();
	} else {
		_uint iSound = SOUND::SD_KIND::EMERALD_DROPALT00 + m_pGameInstance->Random_Int(0, 4);
		m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, false);
		
		m_fMinimumWaitTime -= fTimeDelta;
	}
	m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), (m_fAccumultatedDuration + (2.f - m_fMinimumWaitTime)) * 2.f);
	m_pTransformCom->Set_State(STATE::POSITION, m_pTransformCom->Get_EstimatedPositionByMomentum());
	m_pColliderCom->Update(m_pTransformCom->Get_XMWorldMatrix());
}

void CDropItem::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::SHADOW, this, *vPos, m_pTransformCom->Get_Radius());
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
	m_pGameInstance->Add_ColliderGroup(ENUM_CLASS(COLLIDABLEOBJECT::ITEM), m_pColliderCom);
}

HRESULT CDropItem::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;


	_uint		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (_uint i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_Material((_uint)i, m_pShaderCom, "g_DiffuseTexture", 1, 0))) {
			return E_FAIL;
		}
		if (FAILED(m_pModelCom->Bind_Material(i, m_pShaderCom, "g_NormalTexture", aiTextureType_NORMALS, 0))) {
			return E_FAIL;
		}
		if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_MESH::DEFAULT)))) {
			return E_FAIL;
		}

		if (FAILED(m_pModelCom->Render((_uint)i))) {
			return E_FAIL;
		}
	}
	m_pColliderCom->Render();

	return S_OK;
}
HRESULT CDropItem::Render_Shadow()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}

	if (FAILED(m_pGameInstance->Bind_Shadow_Resource(m_pShaderCom, "g_matView", D3DTS::VIEW))) {
		return E_FAIL;
	}

	if (FAILED(m_pGameInstance->Bind_Shadow_Resource(m_pShaderCom, "g_matProj", D3DTS::PROJ))) {
		return E_FAIL;
	}

	_uint		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (_uint i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_BoneMatrices(i, m_pShaderCom, "g_BoneMatrices"))) {
			return E_FAIL;
		}

		if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_MESH::SHADOW)))) {
			return E_FAIL;
		}
		if (FAILED(m_pModelCom->Render(i))) {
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
		CItem::ITEMDESC Desc{};
		Desc.iNumItem = 1;
		Desc.iSerialCode = m_pGameInstance->Random_Int(3, 6);
		CInfoInstance::GetInstance()->Push_Item(CItem::Create(m_pDevice, m_pContext, &Desc));


		_uint iSound = SOUND::SD_KIND::EMERALD_COLLECT00 + m_pGameInstance->Random_Int(0, 4);
		m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, false);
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
	if (FAILED(Add_Component<CModel>("Main_CModel", g_iStaticLevel,
		&m_pModelCom,
		m_pGameInstance->Find_Model_Desc(TEXT("Desc_Emerald"))))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_MESH)))) {
		return E_FAIL;
	}
	DROPITEM_DESC* pDesc = static_cast<DROPITEM_DESC*>(pArg);
	m_iItemCode = pDesc->iItemCode;
	m_vDeltaDirection = pDesc->vDeltaDirection;
	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&(*pDesc).vInitialPos), 1.f));
	{
		if (FAILED(Add_Component<CNavigation>("Main_CNavigation", g_iStaticLevel, &m_pNavigationCom, &pDesc->Desc))) {
			return E_FAIL;
		}
	}
	{
		CBounding_Sphere::BOUNDING_SPHERE_DESC Desc{};
		Desc.eType = COLLIDER::SPHERE;
		Desc.fRadius = 0.8f;
		Desc.vCenter = { 0.f, 0.f, 0.f };
		if (FAILED(Add_Component<CCollider>("Main_CCollider", g_iStaticLevel, &m_pColliderCom, &Desc))) {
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
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}
	return S_OK;
}

void CDropItem::Get_Momentum()
{
	_vector vDest = m_pTarget->Find_Component<CTransform>("Main_CTransform")->Get_State(STATE::POSITION);
	_vector vCurrent = m_pTransformCom->Get_State(STATE::POSITION);
	m_pTransformCom->AccumulateMomentum(XMVectorLerp(vCurrent, vDest, min(m_fAccumultatedDuration / m_fMaxDuration, 1.f)) - vCurrent);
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
