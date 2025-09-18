#include "pch.h"
#include "FontObject_Damage.h"

CFontObject_Damage::CFontObject_Damage(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CFontObject(pDevice, pContext)
{
}

CFontObject_Damage::CFontObject_Damage(const CFontObject_Damage& rhs)
	:CFontObject(rhs)
{
}

void CFontObject_Damage::Priority_Update(_float fTimeDelta)
{
	m_pTransformCom->RewindMomentum();
}

void CFontObject_Damage::Update(_float fTimeDelta)
{
	m_fAccumultatedDuration += fTimeDelta;
	if (m_fMaxDuration <= m_fAccumultatedDuration) {
		m_isDead = true;
	}
	if (0.65f > (m_fAccumultatedDuration / m_fMaxDuration)) {
		_vector momentum = m_pTransformCom->Get_Speed() * XMLoadFloat3(&m_vInitialDirection);
		m_pTransformCom->AccumulateMomentum(momentum);
	}
	else {
		_vector momentum = XMVectorSet(0.f, -0.05f, 0.f, 0.f);
		m_pTransformCom->AccumulateMomentum(momentum);
	}
	m_pTransformCom->Set_State(STATE::POSITION, m_pTransformCom->Get_EstimatedPositionByMomentum());
}

void CFontObject_Damage::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::UI, this, *vPos, m_pTransformCom->Get_Radius());
	_float3 vPosToScreen = { vPos->x, vPos->y, vPos->z };

	D3D11_VIEWPORT	viewPort;
	_uint TargetViewPort = 1;
	m_pContext->RSGetViewports(&TargetViewPort, &viewPort);

	_float3 vScreenPos = CMyTools::WorldToScreen(vPosToScreen, XMMatrixIdentity(), m_pGameInstance->Get_Transform_Matrix(D3DTS::VIEW), m_pGameInstance->Get_Transform_Matrix(D3DTS::PROJ), viewPort);
	m_vViewPortPos = { vScreenPos.x, vScreenPos.y };
}

HRESULT CFontObject_Damage::Render()
{
	__super::Render();
	return S_OK;
}

HRESULT CFontObject_Damage::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CFontObject_Damage::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	FONTOBJECTDAMAGE_DESC* pDesc = static_cast<FONTOBJECTDAMAGE_DESC*>(pArg);
	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&pDesc->vInitialPos), 1.f));
	m_wstrContents = *pDesc->pContents;
	m_vColor = pDesc->vColor;
	m_vInitialDirection = pDesc->vInitialDirection;
	m_fMaxDuration = pDesc->fMaxDuration;
	m_bCritical = pDesc->bCritical;

	return S_OK;
}

HRESULT CFontObject_Damage::Bind_ShaderResources()
{
	return S_OK;
}

HRESULT CFontObject_Damage::Ready_Components(void* pArg) {
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}
CFontObject_Damage* CFontObject_Damage::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CFontObject_Damage* pInstance = new CFontObject_Damage(pDevice, pContext);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CFontObject_Damage");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CFontObject_Damage* CFontObject_Damage::Clone(void* pArg, CGameObject* pOwner)
{
	CFontObject_Damage* pInstance = new CFontObject_Damage(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CFontObject_Damage");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CFontObject_Damage::Free() {
	__super::Free();
}
void CFontObject_Damage::Describe_Entity()
{
}