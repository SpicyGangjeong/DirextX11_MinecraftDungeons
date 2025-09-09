#include "pch.h"
#include "State_RedStoneMonstrosity_Shorkwave.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"

CState_RedStoneMonstrosity_Shorkwave::CState_RedStoneMonstrosity_Shorkwave(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_RedStoneMonstrosity(pDevice, pContext)
{
}

HRESULT CState_RedStoneMonstrosity_Shorkwave::OnAttacked()
{
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Shorkwave::Await()
{
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Shorkwave::Enter()
{
	Enable_State(REDSTONEMONSTROSITY_STATE::SHORKWAVE);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Shorkwave::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModel->IsFinishedAnim()) {
		m_pFSM->ChangeState(IDLE);
	}
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Shorkwave::Exit()
{
	Disable_State(REDSTONEMONSTROSITY_STATE::SHORKWAVE);
	return S_OK;
}

HRESULT CState_RedStoneMonstrosity_Shorkwave::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	_float LerpDuration = { 0.1f };
	LerpDuration = { 0.06f };
	m_iCurrentAnimIndex = { 3 };
	m_bLoopAnim = { true };
	State_RedStoneMonstrosity_Shorkwave_DESC* pDesc = static_cast<State_RedStoneMonstrosity_Shorkwave_DESC*>(pArg);

	return S_OK;
}

CState_RedStoneMonstrosity_Shorkwave* CState_RedStoneMonstrosity_Shorkwave::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_RedStoneMonstrosity_Shorkwave* pInstance = new CState_RedStoneMonstrosity_Shorkwave(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_RedStoneMonstrosity_Shorkwave");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_RedStoneMonstrosity_Shorkwave::Free()
{
	__super::Free();


}

void CState_RedStoneMonstrosity_Shorkwave::Describe_Entity()
{
}

