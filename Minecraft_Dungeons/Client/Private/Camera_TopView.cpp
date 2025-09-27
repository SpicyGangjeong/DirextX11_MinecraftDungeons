#include "pch.h"
#include "Camera_TopView.h"
#include "Shader.h"
#include "InfoInstance.h"

CCamera_TopView::CCamera_TopView(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CCamera(pDevice, pContext)
{
}

CCamera_TopView::CCamera_TopView(const CCamera_TopView& rhs)
	: CCamera(rhs)
{
}

void CCamera_TopView::Priority_Update(_float fTimeDelta)
{
	if (false == m_bActive) {
		return;
	}
	m_pTransformCom->Set_State(STATE::POSITION, m_pFollowTarget->Get_Component<CTransform>()->Get_State(STATE::POSITION));
	m_pTransformCom->LookAt(m_pLookTarget->Get_Component<CTransform>()->Get_State(STATE::POSITION));

	__super::Bind_Matrices();
}

void CCamera_TopView::Update(_float fTimeDelta)
{
}

void CCamera_TopView::Late_Update(_float fTimeDelta)
{
}

HRESULT CCamera_TopView::Render()
{
	return S_OK;
}

HRESULT CCamera_TopView::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CCamera_TopView::Initialize(void* pArg)
{

	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CCamera_TopView::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CCamera_TopView::Bind_ShaderResources()
{
	return S_OK;
}

CCamera_TopView* CCamera_TopView::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CCamera_TopView* pInstance = new CCamera_TopView(pDevice, pContext);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CCamera_TopView");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CCamera_TopView::Clone(void* pArg, CGameObject* pOwner)
{
	CCamera_TopView* pInstance = new CCamera_TopView(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CCamera_TopView");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CCamera_TopView::Free()
{
	__super::Free();
}

void CCamera_TopView::Describe_Entity()
{
}
