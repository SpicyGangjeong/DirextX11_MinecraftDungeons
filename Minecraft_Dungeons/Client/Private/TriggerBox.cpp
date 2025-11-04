#include "pch.h"
#include "TriggerBox.h"

CTriggerBox::CTriggerBox(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CGameObject(pDevice, pContext)
{
}

CTriggerBox::CTriggerBox(const CTriggerBox& rhs)
	:CGameObject(rhs)
{
}
void CTriggerBox::Update(_float fTimeDelta)
{
	m_pColliderCom->Update(m_pTransformCom->Get_XMWorldMatrix());
}

void CTriggerBox::Late_Update(_float fTimeDelta)
{
	m_pGameInstance->Add_ColliderGroup(ENUM_CLASS(COLLIDABLEOBJECT::TRIGGERBOX), m_pColliderCom);
}
#ifdef _DEBUG
HRESULT CTriggerBox::Render()
{
	m_pColliderCom->Render();
	return S_OK;
}
#endif // _DEBUG

void CTriggerBox::OnCollision(CGameObject* pOther)
{
	for (function<void(const _float4x4*)> func : m_funcEvents) {
		func(m_pTransformCom->Get_WorldMatrixPtr());
	}
	m_bDead = true;
}
HRESULT CTriggerBox::Register(_string& strKey, function<void(const _float4x4*)> funcEvent)
{
	if (m_strEventName.compare(strKey) == 0) {
		m_funcEvents.push_back(funcEvent);
		return S_OK;
	}
	return E_FAIL;
}

_string* CTriggerBox::ReadBox()
{
	return &m_strEventName;
}

HRESULT CTriggerBox::Initialize_Prototype()
{
	return S_OK;
}
HRESULT CTriggerBox::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT		CTriggerBox::Ready_Components(void* pArg)
{
	TRIGGERBOX_DESC* pDesc = static_cast<TRIGGERBOX_DESC*>(pArg);
	m_strEventName = pDesc->strEventName;
	{
		CTransform::TRANSFORM_DESC TransformDesc = {};
		TransformDesc.fRadius = 10.f;
		TransformDesc.fRotationPerSec = 0.f;
		TransformDesc.fSpeedPerSec = 0.f;
		if (FAILED(__super::Ready_Components(&TransformDesc))) {
			return E_FAIL;
		}
		m_pTransformCom->Set_Scale(pDesc->vScale);
		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&pDesc->vTranslation), 1.f));
	}
	{
		CBounding_AABB::BOUNDING_AABB_DESC BoundingDesc = {};
		BoundingDesc.eType = COLLIDER::AABB;
		BoundingDesc.vCenter = { 0.f, 0.f, 0.f };
		BoundingDesc.vSize = { 1.f, 1.f, 1.f };
		m_pColliderCom = m_pGameInstance->Clone_Prototype<CCollider>(g_iStaticLevel, &BoundingDesc, this);
		if (nullptr == m_pColliderCom) {
			return E_FAIL;
		}
	}
	return S_OK;
}
CTriggerBox* CTriggerBox::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CTriggerBox* pInstance = new CTriggerBox(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CTriggerBox");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CTriggerBox* CTriggerBox::Clone(void* pArg, CGameObject* pOwner)
{
	CTriggerBox* pInstance = new CTriggerBox(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CTriggerBox");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CTriggerBox::Free()
{
	__super::Free();
	SAFE_RELEASE(m_pColliderCom);
}

HRESULT CTriggerBox::Bind_ShaderResources()
{
	return E_NOTIMPL;
}

void CTriggerBox::Describe_Entity()
{
}
