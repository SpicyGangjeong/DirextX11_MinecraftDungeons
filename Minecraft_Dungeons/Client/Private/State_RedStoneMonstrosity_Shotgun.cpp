#include "pch.h"
#include "State_RedStoneMonstrosity_Shotgun.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"

CState_RedStoneMonstrosity_Shotgun::CState_RedStoneMonstrosity_Shotgun(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_RedStoneMonstrosity(pDevice, pContext)
{
}

HRESULT CState_RedStoneMonstrosity_Shotgun::OnAttacked()
{
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Shotgun::Await()
{
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Shotgun::Enter()
{
	Enable_State(REDSTONEMONSTROSITY_STATE::SHOTGUN);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Shotgun::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModel->IsFinishedAnim()) {
		m_pFSM->ChangeState(IDLE);
	}
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Shotgun::Exit()
{
	Disable_State(REDSTONEMONSTROSITY_STATE::SHOTGUN);
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Shotgun::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	_float LerpDuration = { 0.1f };
	LerpDuration = { 0.06f };
	m_iCurrentAnimIndex = { 6 };
	m_bLoopAnim = { true };
	State_RedStoneMonstrosity_Shotgun_DESC* pDesc = static_cast<State_RedStoneMonstrosity_Shotgun_DESC*>(pArg);

	return S_OK;
}

CState_RedStoneMonstrosity_Shotgun* CState_RedStoneMonstrosity_Shotgun::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_RedStoneMonstrosity_Shotgun* pInstance = new CState_RedStoneMonstrosity_Shotgun(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_RedStoneMonstrosity_Shotgun");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_RedStoneMonstrosity_Shotgun::Free()
{
	__super::Free();


}

void CState_RedStoneMonstrosity_Shotgun::Describe_Entity()
{
}

