#include "pch.h"

#include "HitBox.h"


CHitBox::CHitBox(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CGameObject(pDevice, pContext)
{
}

CHitBox::CHitBox(const CHitBox& rhs)
	:CGameObject(rhs)
{
}

void CHitBox::Priority_Update(_float fTimeDelta)
{
}

void CHitBox::Update(_float fTimeDelta)
{
	if (true == m_isDead) {
		return;
	}
	m_Info.fDuration -= fTimeDelta;
	if (m_Info.fDuration <= 0.f) {
		m_Info.fDuration = 0.f;
		m_isDead = true;
	}
	m_pTransformCom->Set_State(STATE::POSITION, m_pTransformCom->Get_State(STATE::POSITION) + XMLoadFloat3(&m_Info.vDeltaDirection) * m_Info.fSpeed);
	m_pTransformCom->Mult_Scale(m_Info.vDeltaScale);

	m_pColliderCom->Update(m_pTransformCom->Get_XMWorldMatrix());
}

void CHitBox::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
	m_pGameInstance->Add_ColliderGroup(m_Info.iColliderGroup, m_pColliderCom);
}

HRESULT CHitBox::Render()
{
#ifdef _DEBUG
	m_pColliderCom->Render();
#endif
	return S_OK;
}

HRESULT CHitBox::Initialize(HITBOX_DESC* pDesc)
{
	return E_NOTIMPL;
}

HRESULT CHitBox::Finalize()
{
	if (m_Info.iColliderGroup == ENUM_CLASS(COLLIDABLEOBJECT::ALLY_HITBOX)) {
		while (NOT(m_qOpponents.empty()))
		{
			SAFE_RELEASE(m_qOpponents.front());
			m_qOpponents.pop();
		}
	}

	SAFE_RELEASE(m_Info.pCaster);
	SAFE_RELEASE(m_pColliderCom);
	return S_OK;
}

void CHitBox::OnCollision(CGameObject* pOther)
{
	m_qOpponents.push(pOther);
	SAFE_ADDREF(pOther);
	if (nullptr != m_Info.pCaster) {
		m_Info.pCaster->OnHit(pOther);
	}

	m_isDead = true;
}

HRESULT CHitBox::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CHitBox::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CHitBox::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC DescTransform = {};
	DescTransform.fRadius = 5.f;
	DescTransform.fRotationPerSec = 0.f;
	DescTransform.fSpeedPerSec = 0.f;
	if (FAILED(__super::Ready_Components(&DescTransform))) {
		return E_FAIL;
	}
	HITBOX_DESC* pDesc = static_cast<HITBOX_DESC*>(pArg);
	m_Info = pDesc->pInfo;
	SAFE_ADDREF(m_Info.pCaster);
	if (FAILED(Add_Component<CCollider>(ENUM_CLASS(LEVEL::STATIC), reinterpret_cast<CCollider**>(&m_pColliderCom), pDesc->pBoundingDesc))) {
		return E_FAIL;
	}
	m_pTransformCom->Set_WorldMatrix(XMLoadFloat4x4(&m_Info.worldMatrix));

	return S_OK;
}

CHitBox* CHitBox::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CHitBox* pInstance = new CHitBox(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CHitBox");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CHitBox* CHitBox::Clone(void* pArg, CGameObject* pOwner)
{
	CHitBox* pInstance = new CHitBox(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CHitBox");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CHitBox::Free()
{
	__super::Free();

	Finalize();
}

void CHitBox::Describe_Entity()
{
}

HRESULT CHitBox::Bind_ShaderResources()
{
	return E_NOTIMPL;
}
