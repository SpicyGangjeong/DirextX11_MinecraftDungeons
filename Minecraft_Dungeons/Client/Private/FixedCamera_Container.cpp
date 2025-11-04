#include "pch.h"
#include "FixedCamera_Container.h"
#include "CamPosition_Hangger.h"
#include "Camera_Gaze.h"
#include "Layer.h"
#include "Player.h"
#include "CamPosition_Player.h"

CFixedCamera_Container::CFixedCamera_Container(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :CContainerObject(pDevice, pContext)
{
}

CFixedCamera_Container::CFixedCamera_Container(const CFixedCamera_Container& rhs)
    :CContainerObject(rhs)
{
}

void CFixedCamera_Container::Priority_Update(_float fTimeDelta)
{
    __super::Priority_Update(fTimeDelta);
}

void CFixedCamera_Container::Update(_float fTimeDelta)
{
    __super::Update(fTimeDelta);
    if (true == m_pCamera->IsActive() && true == m_bNextFrameUnBined) {
        m_pGameInstance->Bind_Camera(CURRENT_LEVEL, TEXT("CAM_TOPVIEW"), true);
    }
    if (true == m_bActive) {
        m_bActive = false;
    }
    m_bNextFrameUnBined = true;
}

void CFixedCamera_Container::Late_Update(_float fTimeDelta)
{
    __super::Late_Update(fTimeDelta);
    _float4 vPos = {}; XMStoreFloat4(&vPos, m_pTransformCom->Get_State(STATE::POSITION));
    m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, vPos, m_pTransformCom->Get_Radius());
    m_pGameInstance->Add_ColliderGroup(m_iCollisionID, m_pColliderCom);
}

HRESULT CFixedCamera_Container::Render()
{
#ifdef _DEBUG
    m_pColliderCom->Render();
#endif
    return S_OK;
}

void CFixedCamera_Container::OnCollision(CGameObject* pOther)
{
    if (pOther->GetCollisionID() == ENUM_CLASS(COLLIDABLEOBJECT::PLAYER)) {
        if (false == m_bActive){
            m_bActive = true;
            m_bNextFrameUnBined = false;
            if (false == m_pCamera->IsActive()) {
                m_pGameInstance->Bind_Camera(CURRENT_LEVEL, m_wstrCameraKey, false);
            }
        }
    }
}

void CFixedCamera_Container::OnHit(CGameObject* pOther, CGameObject* pCaller)
{
}

HRESULT CFixedCamera_Container::Bind_ShaderResources()
{
    return S_OK;
}

HRESULT CFixedCamera_Container::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CFixedCamera_Container::Initialize(void* pArg)
{
    FIXEDCAMERACONTAINER_DESC* pDesc = static_cast<FIXEDCAMERACONTAINER_DESC*>(pArg);
    m_iCollisionID = ENUM_CLASS(COLLIDABLEOBJECT::REGION);
    if (FAILED(__super::Initialize(nullptr))) {
        return E_FAIL;
    }
    if (FAILED(Ready_Components(pDesc))) {
        return E_FAIL;
    }
    if (FAILED(Ready_PartObjects(pDesc))) {
        return E_FAIL;
    }

    return S_OK;
}
HRESULT CFixedCamera_Container::Ready_Components(FIXEDCAMERACONTAINER_DESC* pArg)
{
    _fmatrix WorldMatrix = XMLoadFloat4x4(pArg->pColliderRegion);
    m_pTransformCom->Set_WorldMatrix(WorldMatrix);
    {
        CBounding_AABB::BOUNDING_AABB_DESC AABBDesc = {};
        AABBDesc.eType = COLLIDER::AABB;
        AABBDesc.vSize = { 1.f, 1.f, 1.f };
        AABBDesc.vCenter = { 0.f, 0.f, 0.f };

        /* Com_AABB */
        if (FAILED(Add_Component<CCollider>("Main_CCollider", g_iStaticLevel, &m_pColliderCom, &AABBDesc))) {
            return E_FAIL;
        }
        m_pColliderCom->Update(m_pTransformCom->Get_XMWorldMatrix());
    }
    return S_OK;
}
HRESULT CFixedCamera_Container::Ready_PartObjects(FIXEDCAMERACONTAINER_DESC* pArg)
{
    {
        CCamPosition_Hangger::CAMERAPOSITION_HANGGER_DESC Desc = {};
        Desc.pParentTransform = m_pTransformCom;
        Desc.pFixedPosition = pArg->pFixedPosition;
        if (FAILED(Add_PartObject<CCamPosition_Hangger>("Cam_Hangging_Follow", g_iStaticLevel, &m_pCamPosition_Hangger_FollowPart, &Desc))) {
            return E_FAIL;
        }
    }
    {
        CCamera_Gaze::CAMERA_GAZE_DESC Desc{};
        Desc.fFovy = XMConvertToRadians(60.0f);
        Desc.fNear = 0.1f;
        Desc.fFar = 300.f;
        Desc.fSpeedPerSec = 5.f;
        Desc.fRotationPerSec = XMConvertToRadians(90.f);
        Desc.bFollowLerp = false;
        Desc.bLookLerp = false;
        Desc.bTransitionLerp = true;
        Desc.pFollowTarget = m_pCamPosition_Hangger_FollowPart;
        Desc.pLookTarget = m_pGameInstance->Get_Layer(NEXT_LEVEL, LAYER_PLAYER)->Get_Object<CPlayer>();
        Desc.iPriority = 66;

        if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CCamera_Gaze>(g_iStaticLevel, NEXT_LEVEL, LAYER_CAMERA, &Desc, nullptr, (CGameObject**)&m_pCamera))) {
            return E_FAIL;
        }
        SAFE_ADDREF(m_pCamera);
        m_wstrCameraKey = CMyTools::ToWstring(*pArg->pEventName);
        m_pGameInstance->Add_Camera(NEXT_LEVEL, m_pCamera, m_wstrCameraKey);
    }
    return S_OK;
}

CFixedCamera_Container* CFixedCamera_Container::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    CFixedCamera_Container* pInstance = new CFixedCamera_Container(pDevice, pContext);

    if (FAILED(pInstance->Initialize_Prototype()))
    {
        MSG_BOX("Failed to Created : CFixedCamera_Container");
        SAFE_RELEASE(pInstance);
    }

    return pInstance;
}
CFixedCamera_Container* CFixedCamera_Container::Clone(void* pArg, class CGameObject* pOwner)
{
    CFixedCamera_Container* pInstance = new CFixedCamera_Container(*this);
    pInstance->m_pOwner = pOwner;
    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX("Failed to Cloned : CFixedCamera_Container");
        SAFE_RELEASE(pInstance);
    }

    return pInstance;
}
void CFixedCamera_Container::Free()
{
    for (auto& Pair : m_PartObjects) {
        Pair.second->Set_Dead();
    }

    __super::Free();

    SAFE_RELEASE(m_pColliderCom);
    SAFE_RELEASE(m_pCamera);
    SAFE_RELEASE(m_pCamPosition_Hangger_FollowPart);
}
void CFixedCamera_Container::Describe_Entity()
{
    
}