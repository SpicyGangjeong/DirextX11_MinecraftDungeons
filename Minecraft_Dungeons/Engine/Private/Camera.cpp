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
    D3D11_VIEWPORT vp = {};
    _uint iTargetVP = 1;
    m_pContext->RSGetViewports(&iTargetVP, &vp);

    CAMERA_DESC* pDesc = static_cast<CAMERA_DESC*>(pArg);
    m_fFovy  = pDesc->fFovy;
    m_fAspect  = vp.Width / vp.Height;
    m_fNear  = pDesc->fNear;
    m_fFar  = pDesc->fFar;
    m_bTransitionLerp  = pDesc->bTransitionLerp;
    m_bLookLerp  = pDesc->bLookLerp;
    m_bFollowLerp  = pDesc->bFollowLerp;
    m_bActive = false;
    m_pFollowTarget = pDesc->pFollowTarget;
    SAFE_ADDREF(m_pFollowTarget);
    m_pLookTarget  = pDesc->pLookTarget;
    SAFE_ADDREF(m_pLookTarget);


    return S_OK;
}

HRESULT CCamera::Bind_Matrices()
{
    if (true == m_bActive) {
        m_pGameInstance->Set_Transform(D3DTS::VIEW, XMMatrixInverse(nullptr, XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr())));
        m_pGameInstance->Set_Transform(D3DTS::PROJ, XMMatrixPerspectiveFovLH(m_fFovy, m_fAspect, m_fNear, m_fFar));
    }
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
    
    return S_OK;
}

void CCamera::Free()
{
    __super::Free();

    SAFE_RELEASE(m_pFollowTarget);
    SAFE_RELEASE(m_pLookTarget);
}
