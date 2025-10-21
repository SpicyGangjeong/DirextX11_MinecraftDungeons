#include "pch.h"
#include "State_ShadowClone_Run.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSMPart.h"

CState_ShadowClone_Run::CState_ShadowClone_Run(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_ShadowClone(pDevice, pContext)
{
}

HRESULT CState_ShadowClone_Run::OnAttacked()
{
	return S_OK;
}

HRESULT CState_ShadowClone_Run::Await()
{
	return S_OK;
}

HRESULT CState_ShadowClone_Run::Enter()
{
	Enable_State(m_eState);
	ChangeAnim();
	LookAtMousePos();
	_float4 vTemp = *m_pInfoInstance->Get_BeforeMousePickedCellPos();
	m_vDestination = { vTemp.x, vTemp.y, vTemp.z };
	return S_OK;
}

HRESULT CState_ShadowClone_Run::Update(_float fDeltaTime)
{
	Move(fDeltaTime);
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	KeyInput();
	if (IsEnable(SHADOWCLONE_STATE::RUN) && 2.f > XMVectorGetX(XMVector3LengthSq(XMLoadFloat3(&m_vDestination) - m_pTransform->Get_State(STATE::POSITION)))) {
		m_pFSM->ChangeState(SHADOWCLONE_STATE::IDLE);
	}
	return S_OK;
}

HRESULT CState_ShadowClone_Run::Exit()
{
	Disable_State(m_eState);
	return S_OK;
}

HRESULT CState_ShadowClone_Run::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	State_ShadowClone_Run_DESC* pDesc = static_cast<State_ShadowClone_Run_DESC*>(pArg);
	m_fMinimumApproacingDistance = pDesc->fMinimumApproacingDistance;

	return S_OK;
}

void CState_ShadowClone_Run::Move(_float fDeltaTime)
{
	_float fSpeed = m_pTransform->Get_Speed() * fDeltaTime;
	_vector vPos = m_pTransform->Get_State(STATE::POSITION);
	_vector vDirection = XMLoadFloat3(&m_vDestination) - vPos;
	vDirection = fSpeed * XMVector3Normalize(vDirection);

	m_pTransform->AccumulateMomentum(vDirection);
}
CState_ShadowClone_Run* CState_ShadowClone_Run::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_ShadowClone_Run* pInstance = new CState_ShadowClone_Run(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_ShadowClone_Run");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_ShadowClone_Run::Free()
{
	__super::Free();


}

void CState_ShadowClone_Run::Describe_Entity()
{
}

