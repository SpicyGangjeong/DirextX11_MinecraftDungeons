#include "pch.h"
#include "Camera.h"

CCamera::CCamera(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CGameObject(pDevice, pContext)
{
}

CCamera::CCamera(const CCamera& rhs)
    : CGameObject(rhs)
{
}

HRESULT CCamera::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CCamera::Initialize(void* pArg)
{
    if (FAILED(__super::Initialize(pArg))) {
        return E_FAIL;
    }
    CAMERA_DESC* pDesc = static_cast<CAMERA_DESC*>(pArg);
    m_fFovy = pDesc->fFovy;
    D3D11_VIEWPORT vp;
    _uint iTargetVP = 1;
    m_pContext->RSGetViewports(&iTargetVP, &vp);

    m_fAspect = vp.Width / vp.Height;
    m_fNear = pDesc->fNear;
    m_fFar = pDesc->fFar;

    return S_OK;
}

void CCamera::Priority_Update(_float fTimeDelta)
{
}

void CCamera::Update(_float fTimeDelta)
{
}

void CCamera::Late_Update(_float fTimeDelta)
{
}

HRESULT CCamera::Render()
{

    return S_OK;
}

HRESULT CCamera::Ready_Components(void* pArg)
{
    if (FAILED(__super::Ready_Components(pArg))) {
        return E_FAIL;
    }



    CAMERA_DESC* pDesc = static_cast<CAMERA_DESC*>(pArg);

    m_pTransformCom->Set_State(STATE::POSITION, XMLoadFloat3(&pDesc->vEye));
    m_pTransformCom->LookAt(XMLoadFloat3(&pDesc->vAt));
    
    XMStoreFloat4x4(&m_matProj, XMMatrixPerspectiveFovLH(XMConvertToRadians(60.0f), m_fAspect, m_fNear, m_fFar));

    return S_OK;
}

void CCamera::Free()
{
    __super::Free();


}
