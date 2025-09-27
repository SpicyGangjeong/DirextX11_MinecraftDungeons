#include "pch.h"
#include "CameraArm.h"
#include "GameInstance.h"
#include "InfoInstance.h"

CCameraArm::CCameraArm(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CCamPosition(pDevice, pContext)
{
}

CCameraArm::CCameraArm(const CCameraArm& rhs)
	: CCamPosition(rhs)
{
}

HRESULT CCameraArm::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CCameraArm::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	CameraArm_DESC* pDesc = static_cast<CameraArm_DESC*>(pArg);
	m_fMouseSensor = pDesc->fMouseSensor;
	m_fDistance = pDesc->fDistance;

	m_pTransformCom->Set_State(STATE::POSITION, m_pParentTransformCom->Get_State(STATE::POSITION) + XMVectorSetW(XMLoadFloat3(&pDesc->fEye), 0.f));
	m_pTransformCom->LookAt(XMVectorSetW(XMLoadFloat3(&pDesc->fAt), 1.f));

	return S_OK;
}

void CCameraArm::Priority_Update(_float fTimeDelta)
{
	if (m_pGameInstance->Mouse_Down(DIM_MBUTTON)) {
		m_pGameInstance->Toggle_MouseCenter();
	}
	if (m_pGameInstance->Mouse_Pressing(DIM_RBUTTON)) {
		CInfoInstance::GetInstance()->PickCells(m_pTransformCom->Get_WorldMatrixInv());
	}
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
	m_pTransformCom->Set_State(STATE::POSITION, m_pParentTransformCom->Get_State(STATE::POSITION) - XMVector3Normalize(m_pTransformCom->Get_State(STATE::LOOK)) * m_fDistance);
}

void CCameraArm::Update(_float fTimeDelta)
{
}

void CCameraArm::Late_Update(_float fTimeDelta)
{
}

HRESULT CCameraArm::Render()
{
	return S_OK;
}

HRESULT CCameraArm::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC DescTransfrom = {};
	DescTransfrom.fRadius = 30.f;
	DescTransfrom.fRotationPerSec = 0.f;
	DescTransfrom.fSpeedPerSec = 0.f;
	if (FAILED(__super::Ready_Components(&DescTransfrom))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CCameraArm::Bind_ShaderResources()
{
	return S_OK;
}

CCameraArm* CCameraArm::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CCameraArm* pInstance = new CCameraArm(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CCameraArm");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CCameraArm* CCameraArm::Clone(void* pArg, class CGameObject* pOWner)
{
	CCameraArm* pInstance = new CCameraArm(*this);
	pInstance->m_pOwner = pOWner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CCameraArm");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CCameraArm::Free()
{
	__super::Free();
}

void CCameraArm::Describe_Entity()
{
}
