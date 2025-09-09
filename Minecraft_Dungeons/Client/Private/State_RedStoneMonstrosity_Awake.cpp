#include "pch.h"
#include "State_RedStoneMonstrosity_Awake.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "RedStoneMonstrosity.h"
#include "FSM.h"

CState_RedStoneMonstrosity_Awake::CState_RedStoneMonstrosity_Awake(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_RedStoneMonstrosity(pDevice, pContext)
{
}

HRESULT CState_RedStoneMonstrosity_Awake::OnAttacked()
{
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Awake::Await()
{
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Awake::Enter()
{
	Enable_State(REDSTONEMONSTROSITY_STATE::AWAKE);
	ChangeAnim();
	if (FALSE != m_pModel->TogglePause_Animation()) { // 0(false) -> 정지상태 1(true) -> 재생상태
		m_pModel->TogglePause_Animation(); // Enter라면 정지상태를 보장 
	}

	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Awake::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (*m_pTargetDistance < 10.f) {
		if (TRUE != m_pModel->TogglePause_Animation()) { // 0(false) -> 정지상태 1(true) -> 재생상태
			m_pModel->TogglePause_Animation(); // 거리가 가까워졌다면 재생상태 보장 
		}
		if (true == m_pModel->IsFinishedAnim()) {
			m_pFSM->ChangeState(REDSTONEMONSTROSITY_STATE::IDLE);
		}
	}

	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Awake::Exit()
{
	Disable_State(REDSTONEMONSTROSITY_STATE::AWAKE);
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Awake::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	_float LerpDuration = { 0.1f };
	LerpDuration = { 0.06f };
	m_iCurrentAnimIndex = { 10 };
	m_bLoopAnim = { true };
	State_RedStoneMonstrosity_Awake_DESC* pDesc = static_cast<State_RedStoneMonstrosity_Awake_DESC*>(pArg);

	return S_OK;
}

CState_RedStoneMonstrosity_Awake* CState_RedStoneMonstrosity_Awake::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_RedStoneMonstrosity_Awake* pInstance = new CState_RedStoneMonstrosity_Awake(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_RedStoneMonstrosity_Awake");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_RedStoneMonstrosity_Awake::Free()
{
	__super::Free();


}

void CState_RedStoneMonstrosity_Awake::Describe_Entity()
{
}
