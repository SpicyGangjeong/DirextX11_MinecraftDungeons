#include "pch.h"
#include "State_Player_Run.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "Camera_Player.h"
#include "Layer.h"
#include "FSM.h"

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

	}
	else if (SUCCEEDED(InputAttack())) {
		m_pFSM->ChangeState(PLAYER_STATE::ATTACK);
	}
	else if (SUCCEEDED(InputRun())) {

	}
	else {
		m_pFSM->ChangeState(PLAYER_STATE::IDLE);
	}
}

HRESULT CState_Player_Run::Exit()
{
	Disable_State(PLAYER_STATE::RUN);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;
	return S_OK;
}

void CState_Player_Run::Move(_float fDeltaTime)
{
	{
		//CTransform* pCamTransform = m_pGameInstance->Get_Layer(ENUM_CLASS(LEVEL::GAMEPLAY), LAYER_CAMERA)->Get_Object_Reverse<CCamera_Player>()->Get_Component<CTransform>();

		//if (m_pGameInstance->Key_Pressing(DIK_W)) {
		//	pCamTransform->Set_State(Engine::STATE::POSITION, pCamTransform->Get_State(Engine::STATE::POSITION) + m_pTransform->Go_Straight(fDeltaTime));
		//}
		//if (m_pGameInstance->Key_Pressing(DIK_S)) {
		//	pCamTransform->Set_State(Engine::STATE::POSITION, pCamTransform->Get_State(Engine::STATE::POSITION) + m_pTransform->Go_Backward(fDeltaTime));
		//}
		//if (m_pGameInstance->Key_Pressing(DIK_A)) {
		//	m_pTransform->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), -fDeltaTime);
		//}
		//if (m_pGameInstance->Key_Pressing(DIK_D)) {
		//	m_pTransform->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), fDeltaTime);
		//}
	}
	CTransform* pCamTransform = m_pGameInstance->Get_Layer(ENUM_CLASS(LEVEL::GAMEPLAY), LAYER_CAMERA)->Get_Object_Reverse<CCamera_Player>()->Get_Component<CTransform>();

	_vector vDirection = 5.f * m_pTransform->Get_State(STATE::LOOK);
	if (m_pGameInstance->Key_Pressing(DIK_W)) { vDirection += XMVector3Normalize(m_pTransform->Get_State(STATE::LOOK)); }
	if (m_pGameInstance->Key_Pressing(DIK_S)) { vDirection -= 5.f * XMVector3Normalize(m_pTransform->Get_State(STATE::LOOK)); } // 뒤로가기는 봉인해야할지도
	if (m_pGameInstance->Key_Pressing(DIK_A)) { vDirection -= XMVector3Normalize(m_pTransform->Get_State(STATE::RIGHT)); }
	if (m_pGameInstance->Key_Pressing(DIK_D)) { vDirection += XMVector3Normalize(m_pTransform->Get_State(STATE::RIGHT)); }
	vDirection = XMVector3Normalize(vDirection);
	if (XMVectorGetX(XMVector3Length(vDirection)) < 1.f - FLT_EPSILON) {
		return;
	}
	XMVectorSetW(vDirection, 1.f);

	_float fSpeed = m_pTransform->Get_Speed() * fDeltaTime;
	_vector vPos = m_pTransform->Get_State(STATE::POSITION);
	_vector vLookPos = vPos + vDirection;
	_vector vMomentum = fSpeed * vDirection;
	
	m_pTransform->LookAt(XMVectorSetW(vLookPos, 1.f));
	m_pTransform->Set_State(STATE::POSITION, XMVectorSetW(vMomentum + vPos, 1.f));
	pCamTransform->Set_State(STATE::POSITION, XMVectorSetW(vMomentum + pCamTransform->Get_State(STATE::POSITION), 1.f));
}

HRESULT CState_Player_Run::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	m_fAnimLerpDuration = { 0.2f, 0.2f };
	m_bLoopAnim = { true, true };
	m_iAdditionalAnimIndexMax = { 6, 3 };
	m_iSteveAnimStartIndex = { 33, m_iAdditionalAnimIndexMax.first };
	m_iReaperAnimStartIndex = { 43, m_iAdditionalAnimIndexMax.second };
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
