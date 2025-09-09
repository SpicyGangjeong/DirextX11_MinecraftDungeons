#include "pch.h"
#include "State_RedStoneMonstrosity_Stun.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"

CState_RedStoneMonstrosity_Stun::CState_RedStoneMonstrosity_Stun(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_RedStoneMonstrosity(pDevice, pContext)
{
}

HRESULT CState_RedStoneMonstrosity_Stun::OnAttacked()
{
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Stun::Await()
{
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Stun::Enter()
{
	Enable_State(REDSTONEMONSTROSITY_STATE::STUN);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Stun::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModel->IsFinishedAnim()) {
		m_pFSM->ChangeState(IDLE);
	}
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Stun::Exit()
{
	Disable_State(REDSTONEMONSTROSITY_STATE::STUN);
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Stun::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	_float LerpDuration = { 0.1f };
	LerpDuration = { 0.06f };
	m_iCurrentAnimIndex = { 8 };
	m_bLoopAnim = { true };
	State_RedStoneMonstrosity_Stun_DESC* pDesc = static_cast<State_RedStoneMonstrosity_Stun_DESC*>(pArg);

	return S_OK;
}

CState_RedStoneMonstrosity_Stun* CState_RedStoneMonstrosity_Stun::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_RedStoneMonstrosity_Stun* pInstance = new CState_RedStoneMonstrosity_Stun(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_RedStoneMonstrosity_Stun");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_RedStoneMonstrosity_Stun::Free()
{
	__super::Free();


}

void CState_RedStoneMonstrosity_Stun::Describe_Entity()
{
}

