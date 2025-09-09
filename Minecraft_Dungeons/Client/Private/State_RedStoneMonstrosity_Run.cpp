#include "pch.h"
#include "State_RedStoneMonstrosity_Run.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"

CState_RedStoneMonstrosity_Run::CState_RedStoneMonstrosity_Run(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_RedStoneMonstrosity(pDevice, pContext)
{
}

HRESULT CState_RedStoneMonstrosity_Run::OnAttacked()
{
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Run::Await()
{
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Run::Enter()
{
	Enable_State(REDSTONEMONSTROSITY_STATE::RUN);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Run::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	_uint iRandomBehavior = m_pGameInstance->Random_Int(0, 5);
	if (*m_pTargetDistance < 10.f) {
		if (2 > iRandomBehavior) {
			m_pFSM->ChangeState(SHORKWAVE);
		}
		else {
			m_pFSM->ChangeState(SHOTGUN);
		}
	}
	else if (*m_pTargetDistance < 25.f) {
		if (2 > iRandomBehavior) {
			m_pFSM->ChangeState(RUN);
		}
		else if (4 > iRandomBehavior) {
			m_pFSM->ChangeState(SHOT);
		}
		else {
			m_pFSM->ChangeState(CATAPULT);
		}
	}
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Run::Exit()
{
	Disable_State(REDSTONEMONSTROSITY_STATE::RUN);
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Run::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	_float LerpDuration = { 0.1f };
	LerpDuration = { 0.06f };
	m_iCurrentAnimIndex = { 9 };
	m_bLoopAnim = { true };
	State_RedStoneMonstrosity_Run_DESC* pDesc = static_cast<State_RedStoneMonstrosity_Run_DESC*>(pArg);

	return S_OK;
}

CState_RedStoneMonstrosity_Run* CState_RedStoneMonstrosity_Run::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_RedStoneMonstrosity_Run* pInstance = new CState_RedStoneMonstrosity_Run(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_RedStoneMonstrosity_Run");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_RedStoneMonstrosity_Run::Free()
{
	__super::Free();


}

void CState_RedStoneMonstrosity_Run::Describe_Entity()
{
}

