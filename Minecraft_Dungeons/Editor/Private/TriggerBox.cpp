#include "TriggerBox.h"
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

HRESULT CTriggerBox::SaveAsBinary(HANDLE hFile, DWORD& dwByte) {
	_vector vOutScale, vOutRot, vOutTrans = {};
	XMMatrixDecompose(&vOutScale, &vOutRot, &vOutTrans, m_pTransformCom->Get_XMWorldMatrix());
	XMStoreFloat3(&m_Desc.vScale, vOutScale);
	XMStoreFloat3(&m_Desc.vTranslation, vOutTrans);
	WriteFile(hFile, &m_Desc, sizeof(TRIGGERBOX_DESC), &dwByte, nullptr);
	return S_OK;
}

HRESULT CTriggerBox::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	if (!ReadFile(hFile, &m_Desc, sizeof(TRIGGERBOX_DESC), &dwByte, nullptr)) {
		return E_FAIL;
	}
	m_pTransformCom->Set_Scale(m_Desc.vScale);
	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&m_Desc.vTranslation), 1.f));
	return S_OK;
}
void CTriggerBox::Priority_Update(_float fTimeDelta)
{
}

void CTriggerBox::Update(_float fTimeDelta)
{
	m_pColliderCom->Update(m_pTransformCom->Get_XMWorldMatrix());
}

void CTriggerBox::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CTriggerBox::Render()
{
#ifdef _DEBUG
	m_pColliderCom->Render(_float3(0.f, 1.f, 1.f));
#endif
	return S_OK;
}

const TRIGGERBOX_DESC* CTriggerBox::Get_TriggerBoxDesc() const
{
	return &m_Desc;
}

void CTriggerBox::SubtractIndex()
{
	m_Desc.iCellIndex--;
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
	if (nullptr == pArg) {
		return S_OK;
	}
	m_Desc = *static_cast<TRIGGERBOX_DESC*>(pArg);
	m_pTransformCom->Set_WorldMatrix( // apply
		XMMatrixScaling(m_Desc.vScale.x, m_Desc.vScale.y, m_Desc.vScale.z) *
		XMMatrixIdentity() *
		XMMatrixTranslation(m_Desc.vTranslation.x, m_Desc.vTranslation.y, m_Desc.vTranslation.z));
	m_pColliderCom->Update(m_pTransformCom->Get_XMWorldMatrix());
	return S_OK;
}

HRESULT CTriggerBox::Bind_ShaderResources()
{
	return S_OK;
}

HRESULT CTriggerBox::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC DescTransfrom = {};
	DescTransfrom.fRadius = 30.f;
	DescTransfrom.fRotationPerSec = 0.f;
	DescTransfrom.fSpeedPerSec = 0.f;
	if (FAILED(__super::Ready_Components(&DescTransfrom))) {
		return E_FAIL;
	}
	{
		CBounding_AABB::BOUNDING_AABB_DESC AABBDesc = {};
		AABBDesc.eType = COLLIDER::AABB;
		AABBDesc.vSize = { 1.f, 1.f, 1.f };
		AABBDesc.vCenter = { 0.f, AABBDesc.vSize.y * 0.5f, 0.f };

		/* Com_OBB */
		if (FAILED(Add_Component<CCollider>("Main_CCollider", g_iStaticLevel, reinterpret_cast<CCollider**>(&m_pColliderCom), &AABBDesc))) {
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

void CTriggerBox::Describe_Entity()
{
	_uint bModified = { 0 };
	bModified += GUI::InputText("ActiveEvent", m_Desc.strEventName, _MAX_PATH);
	bModified += GUI::DragFloat3("vPosition", reinterpret_cast<_float*>(&m_Desc.vTranslation), 1.f, 0.f, 0.f, "%.1f");
	bModified += GUI::DragFloat3("vScale", reinterpret_cast<_float*>(&m_Desc.vScale), 1.f, 0.f, 0.f, "%.1f");
	if (bModified > 0) {
		m_pTransformCom->Set_WorldMatrix( // apply
			XMMatrixScaling(m_Desc.vScale.x, m_Desc.vScale.y, m_Desc.vScale.z) *
					XMMatrixIdentity() *
					XMMatrixTranslation(m_Desc.vTranslation.x, m_Desc.vTranslation.y, m_Desc.vTranslation.z)
		);
	}
}
