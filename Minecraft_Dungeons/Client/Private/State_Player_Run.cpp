#include "pch.h"
#include "State_Player_Run.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "Camera_Gaze.h"
#include "Layer.h"
#include "FSMPart.h"
#include "Player.h"

CState_Player_Run::CState_Player_Run(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Run::OnAttacked()
{
	return S_OK;
}
HRESULT CState_Player_Run::Await()
{
	return S_OK;
}

HRESULT CState_Player_Run::Enter()
{
	Enable_State(PLAYER_STATE::RUN);
	ChangeAnim();
	_float4 vTemp = *m_pInfoInstance->Get_BeforeMousePickedCellPos();
	m_vDestination = { vTemp.x, vTemp.y, vTemp.z };
	LookAtMousePos();
	return S_OK;
}

HRESULT CState_Player_Run::Update(_float fDeltaTime)
{
	Move(fDeltaTime);

	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}


	return S_OK;
}

void CState_Player_Run::Key_Input()
{
	if (SUCCEEDED(InputSystem())) {

	}
	else if (SUCCEEDED(InputSkill())) {
		ProcessSkill();
	}
	else if (SUCCEEDED(InputAttack())) {
		m_pFSM->ChangeState(PLAYER_STATE::ATTACK);
	}
	else if (SUCCEEDED(InputRun())) {
		_float4 vTemp = *m_pInfoInstance->Get_BeforeMousePickedCellPos();
		m_vDestination = { vTemp.x, vTemp.y, vTemp.z };
		LookAtMousePos();
	}
	else {
		if (IsEnable(PLAYER_STATE::RUN) && 2.f > XMVectorGetX(XMVector3LengthSq(XMLoadFloat3(&m_vDestination) - m_pTransform->Get_State(STATE::POSITION)))) {
			m_pFSM->ChangeState(PLAYER_STATE::IDLE);
		}
	}
}

HRESULT CState_Player_Run::Exit()
{
	Disable_State(PLAYER_STATE::RUN);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;
	return S_OK;
}

void CState_Player_Run::Set_Destination(_float3 vDestination)
{
	m_vDestination = vDestination;

	_vector vDir = XMVectorSetY(XMLoadFloat3(&m_vDestination), XMVectorGetY(m_pTransform->Get_State(STATE::POSITION)));
	m_pTransform->LookAt(XMVectorSetW(vDir, 1.f));
}

void CState_Player_Run::Move(_float fDeltaTime)
{
	_float fSpeed = m_pTransform->Get_Speed() * fDeltaTime;
	_vector vPos = m_pTransform->Get_State(STATE::POSITION);
	_vector vDirection = XMLoadFloat3(&m_vDestination) - vPos;
	vDirection = fSpeed * XMVector3Normalize(vDirection);

	m_pTransform->AccumulateMomentum(vDirection);
}

HRESULT CState_Player_Run::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	m_fAnimLerpDuration = { 0.2f, 0.2f };
	m_bLoopAnim = { true, true };
	m_iAdditionalAnimIndexMax = { 6, 0 };
	m_iSteveAnimStartIndex = { 17, m_iAdditionalAnimIndexMax.first };
	m_iReaperAnimStartIndex = { 15, m_iAdditionalAnimIndexMax.second };
	STATE_PLAYER_RUN_DESC* pDesc = static_cast<STATE_PLAYER_RUN_DESC*>(pArg);

	return S_OK;
}

CState_Player_Run* CState_Player_Run::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_Run* pInstance = new CState_Player_Run(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_Run");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_Run::Free()
{
	__super::Free();


}

void CState_Player_Run::Describe_Entity()
{
}
