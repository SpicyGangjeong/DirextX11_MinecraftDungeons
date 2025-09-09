#include "pch.h"
#include "State_RedStoneMonstrosity_Down.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"

CState_RedStoneMonstrosity_Down::CState_RedStoneMonstrosity_Down(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_RedStoneMonstrosity(pDevice, pContext)
{
}

HRESULT CState_RedStoneMonstrosity_Down::OnAttacked()
{
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Down::Await()
{
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Down::Enter()
{
	Enable_State(REDSTONEMONSTROSITY_STATE::DOWN);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Down::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModel->IsFinishedAnim()) {
		m_pModel->Set_AnimPauseState(TRUE);
	}
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Down::Exit()
{
	Disable_State(REDSTONEMONSTROSITY_STATE::DOWN);
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Down::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	_float LerpDuration = { 0.1f };
	LerpDuration = { 0.06f };
	m_iCurrentAnimIndex = { 1 };
	m_bLoopAnim = { true };
	State_RedStoneMonstrosity_Down_DESC* pDesc = static_cast<State_RedStoneMonstrosity_Down_DESC*>(pArg);

	return S_OK;
}

CState_RedStoneMonstrosity_Down* CState_RedStoneMonstrosity_Down::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_RedStoneMonstrosity_Down* pInstance = new CState_RedStoneMonstrosity_Down(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_RedStoneMonstrosity_Down");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_RedStoneMonstrosity_Down::Free()
{
	__super::Free();


}

void CState_RedStoneMonstrosity_Down::Describe_Entity()
{
}

