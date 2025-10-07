#include "pch.h"
#include "VerticalCamera_Container.h"
#include "CamPosition_Hangger.h"
#include "Camera_Gaze.h"
#include "Layer.h"
#include "Player.h"

CVerticalCamera_Container::CVerticalCamera_Container(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :CContainerObject(pDevice, pContext)
{
}

CVerticalCamera_Container::CVerticalCamera_Container(const CVerticalCamera_Container& rhs)
    :CContainerObject(rhs)
{
}

void CVerticalCamera_Container::Priority_Update(_float fTimeDelta)
{
    __super::Priority_Update(fTimeDelta);
}

void CVerticalCamera_Container::Update(_float fTimeDelta)
{
    __super::Update(fTimeDelta);
    if (true == m_bActive) {
        m_bActive = false;
        m_pGameInstance->Bind_Camera(CURRENT_LEVEL, TEXT("CAM_TOPVIEW"), true);
    }
}

void CVerticalCamera_Container::Late_Update(_float fTimeDelta)
{
    __super::Late_Update(fTimeDelta);
    _float4 vPos = {}; XMStoreFloat4(&vPos, m_pTransformCom->Get_State(STATE::POSITION));
    m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, vPos, m_pTransformCom->Get_Radius());
    m_pGameInstance->Add_ColliderGroup(m_iCollisionID, m_pColliderCom);
}

HRESULT CVerticalCamera_Container::Render()
{
#ifdef _DEBUG
    m_pColliderCom->Render();
#endif
    return S_OK;
}

void CVerticalCamera_Container::OnCollision(CGameObject* pOther)
{
    if (pOther->GetCollisionID() == ENUM_CLASS(COLLIDABLEOBJECT::PLAYER)) {
        if (false == m_bActive) {
            m_bActive = true;
            m_pGameInstance->Bind_Camera(CURRENT_LEVEL, m_wstrCameraKey, true);
        }
        CTransform* pTransform = pOther->Find_Component<CTransform>("Main_CTransform");
        m_pCamPosition_Hangger_FollowPart->Find_Component<CTransform>("Main_CTransform")->Set_State(STATE::POSITION, pTransform->Get_State(STATE::POSITION) + XMVectorSet(0.f, 10.f, 0.f, 0.f));
    }
}

void CVerticalCamera_Container::OnHit(CGameObject* pOther, CGameObject* pCaller)
{
}

HRESULT CVerticalCamera_Container::Bind_ShaderResources()
{
    return S_OK;
}

HRESULT CVerticalCamera_Container::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CVerticalCamera_Container::Initialize(void* pArg)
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
HRESULT CVerticalCamera_Container::Ready_Components(FIXEDCAMERACONTAINER_DESC* pArg)
{
    _fmatrix WorldMatrix = XMLoadFloat4x4(pArg->pColliderRegion);
    m_pTransformCom->Set_WorldMatrix(WorldMatrix);
    {
        CBounding_AABB::BOUNDING_AABB_DESC AABBDesc = {};
        AABBDesc.eType = COLLIDER::OBB;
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
HRESULT CVerticalCamera_Container::Ready_PartObjects(FIXEDCAMERACONTAINER_DESC* pArg)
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

        CCamera_Gaze* pCamera = { nullptr };
        if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CCamera_Gaze>(g_iStaticLevel, NEXT_LEVEL, LAYER_CAMERA, &Desc, nullptr, (CGameObject**)&pCamera))) {
            return E_FAIL;
        }
        m_wstrCameraKey = CMyTools::ToWstring(*pArg->pEventName);
        m_pGameInstance->Add_Camera(NEXT_LEVEL, pCamera, m_wstrCameraKey);
    }
    return S_OK;
}

CVerticalCamera_Container* CVerticalCamera_Container::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    CVerticalCamera_Container* pInstance = new CVerticalCamera_Container(pDevice, pContext);

    if (FAILED(pInstance->Initialize_Prototype()))
    {
        MSG_BOX("Failed to Created : CVerticalCamera_Container");
        SAFE_RELEASE(pInstance);
    }

    return pInstance;
}
CVerticalCamera_Container* CVerticalCamera_Container::Clone(void* pArg, class CGameObject* pOwner)
{
    CVerticalCamera_Container* pInstance = new CVerticalCamera_Container(*this);
    pInstance->m_pOwner = pOwner;
    if (FAILED(pInstance->Initialize(pArg)))
    {
        MSG_BOX("Failed to Cloned : CVerticalCamera_Container");
        SAFE_RELEASE(pInstance);
    }

    return pInstance;
}
void CVerticalCamera_Container::Free()
{
    for (auto& Pair : m_PartObjects) {
        Pair.second->Set_Dead();
    }

    __super::Free();

    SAFE_RELEASE(m_pColliderCom);
    SAFE_RELEASE(m_pCamPosition_Hangger_FollowPart);
}
void CVerticalCamera_Container::Describe_Entity()
{

}