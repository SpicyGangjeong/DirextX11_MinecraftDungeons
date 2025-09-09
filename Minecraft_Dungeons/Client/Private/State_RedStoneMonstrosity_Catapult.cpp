#include "pch.h"
#include "State_RedStoneMonstrosity_Catapult.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"

CState_RedStoneMonstrosity_Catapult::CState_RedStoneMonstrosity_Catapult(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_RedStoneMonstrosity(pDevice, pContext)
{
}

HRESULT CState_RedStoneMonstrosity_Catapult::OnAttacked()
{
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Catapult::Await()
{
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Catapult::Enter()
{
	Enable_State(REDSTONEMONSTROSITY_STATE::CATAPULT);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Catapult::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModel->IsFinishedAnim()) {
		m_pFSM->ChangeState(IDLE);
	}
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Catapult::Exit()
{
	Disable_State(REDSTONEMONSTROSITY_STATE::CATAPULT);
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Catapult::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	_float LerpDuration = { 0.1f };
	LerpDuration = { 0.06f };
	m_iCurrentAnimIndex = { 5 };
	m_bLoopAnim = { true };
	State_RedStoneMonstrosity_Catapult_DESC* pDesc = static_cast<State_RedStoneMonstrosity_Catapult_DESC*>(pArg);

	return S_OK;
}

CState_RedStoneMonstrosity_Catapult* CState_RedStoneMonstrosity_Catapult::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_RedStoneMonstrosity_Catapult* pInstance = new CState_RedStoneMonstrosity_Catapult(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_RedStoneMonstrosity_Catapult");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_RedStoneMonstrosity_Catapult::Free()
{
	__super::Free();


}

void CState_RedStoneMonstrosity_Catapult::Describe_Entity()
{
}

