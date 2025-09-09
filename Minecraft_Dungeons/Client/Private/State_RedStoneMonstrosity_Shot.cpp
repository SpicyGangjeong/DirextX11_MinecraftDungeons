#include "pch.h"
#include "State_RedStoneMonstrosity_Shot.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"

CState_RedStoneMonstrosity_Shot::CState_RedStoneMonstrosity_Shot(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_RedStoneMonstrosity(pDevice, pContext)
{
}

HRESULT CState_RedStoneMonstrosity_Shot::OnAttacked()
{
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Shot::Await()
{
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Shot::Enter()
{
	Enable_State(REDSTONEMONSTROSITY_STATE::SHOT);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Shot::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModel->IsFinishedAnim()) {
		m_pFSM->ChangeState(IDLE);
	}
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Shot::Exit()
{
	Disable_State(REDSTONEMONSTROSITY_STATE::SHOT);
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Shot::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	_float LerpDuration = { 0.1f };
	LerpDuration = { 0.06f };
	m_iCurrentAnimIndex = { 0 };
	m_bLoopAnim = { true };
	State_RedStoneMonstrosity_Shot_DESC* pDesc = static_cast<State_RedStoneMonstrosity_Shot_DESC*>(pArg);

	return S_OK;
}

CState_RedStoneMonstrosity_Shot* CState_RedStoneMonstrosity_Shot::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_RedStoneMonstrosity_Shot* pInstance = new CState_RedStoneMonstrosity_Shot(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_RedStoneMonstrosity_Shot");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_RedStoneMonstrosity_Shot::Free()
{
	__super::Free();


}

void CState_RedStoneMonstrosity_Shot::Describe_Entity()
{
}

