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
    D3D11_VIEWPORT vp = {};
    _uint iTargetVP = 1;
    m_pContext->RSGetViewports(&iTargetVP, &vp);

    m_fAspect = vp.Width / vp.Height;
    m_fNear = pDesc->fNear;
    m_fFar = pDesc->fFar;
    m_bLerp = pDesc->bLerp;

    return S_OK;
}

HRESULT CCamera::Bind_Matrices()
{
    m_pGameInstance->Set_Transform(D3DTS::VIEW, XMMatrixInverse(nullptr, XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr())));
    m_pGameInstance->Set_Transform(D3DTS::PROJ, XMMatrixPerspectiveFovLH(m_fFovy, m_fAspect, m_fNear, m_fFar));

    return S_OK;
}

void CCamera::Active_Camera()
{
    m_bActive = true;
}

void CCamera::DeActive_Camera()
{
    m_bActive = false;
}

void CCamera::Target_Camera(CGameObject* pTarget)
{
    if (nullptr == pTarget) {
        return;
    }
    SAFE_RELEASE(m_pTarget);
    m_pTarget = pTarget;
    SAFE_ADDREF(m_pTarget);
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

    m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&pDesc->vEye), 1.f));
    m_pTransformCom->LookAt(XMVectorSetW(XMLoadFloat3(&pDesc->vAt), 1.f));
    
    return S_OK;
}

void CCamera::Free()
{
    __super::Free();


    SAFE_RELEASE(m_pTarget);
}
