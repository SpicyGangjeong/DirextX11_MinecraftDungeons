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
	GUI::Begin("Transforms");
	GUI::PushID("Look");
	m_pLookTarget->Get_Component<CTransform>()->Describe_Entity();
	GUI::PopID();
	GUI::PushID("Follow");
	m_pFollowTarget->Get_Component<CTransform>()->Describe_Entity();
	GUI::PopID();
	GUI::PushID("Self");
	m_pTransformCom->Describe_Entity();
	GUI::PopID();
	GUI::End();
	if (m_pGameInstance->Mouse_Down(DIM_MBUTTON)) {
		m_pGameInstance->Toggle_MouseCenter();
	}
	if (m_pGameInstance->Mouse_Pressing(DIM_RBUTTON)) {
		CInfoInstance::GetInstance()->PickCells(m_pTransformCom->Get_WorldMatrixInv());
	}
	if (nullptr != m_pLookTarget) {
		CTransform* pTargetTransform = m_pLookTarget->Get_Component<CTransform>();
		_float3	fMove = m_pGameInstance->Get_MouseMove();
		if (m_pGameInstance->Mouse_Moving()) {

			if (fabsf(fMove.x) > 0) {
				m_fAccDegreeY += (fTimeDelta * fMove.x * m_fMouseSensor);
			}
			if (fabsf(fMove.z) > 0) {
				m_pTransformCom->Go_Straight(fTimeDelta * fMove.z * m_fMouseSensor);
			}
		}
		m_pTransformCom->Set_State(STATE::LOOK, XMVector3Normalize(XMVectorSetY(m_pTransformCom->Get_State(STATE::LOOK), 0.f)));
		m_pTransformCom->Rotation(XMConvertToRadians(60.f), XMConvertToRadians(m_fAccDegreeY), 0.f);
		m_pTransformCom->Set_State(STATE::POSITION, pTargetTransform->Get_State(STATE::POSITION) - XMVector3Normalize(m_pTransformCom->Get_State(STATE::LOOK)) * m_fDistance);
		if (true == m_pLookTarget->isDead()) {
			m_pLookTarget = nullptr;
		}
	}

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
	CAMERA_TOPVIEW_DESC* pDesc = static_cast<CAMERA_TOPVIEW_DESC*>(pArg);
	m_fMouseSensor = pDesc->fMouseSensor;
	m_fDistance = pDesc->fDistance;

	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	m_pTransformCom->Set_State(STATE::POSITION, m_pFollowTarget->Get_Component<CTransform>()->Get_State(STATE::POSITION) + XMVectorSet(0.f, 30.f, -10.f, 0.f));
	m_pTransformCom->LookAt(m_pLookTarget->Get_Component<CTransform>()->Get_State(STATE::POSITION));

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
