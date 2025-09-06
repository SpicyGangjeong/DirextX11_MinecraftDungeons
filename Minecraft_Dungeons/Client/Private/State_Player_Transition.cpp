#include "pch.h"
#include "InfoInstance.h"
#include "State_Player_Transition.h"
#include "Body_Player.h"
#include "ContainerObject.h"

CState_Player_Transition::CState_Player_Transition(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Transition::Await()
{
	return S_OK;
}

HRESULT CState_Player_Transition::Enter()
{
	Enable_State(TRANSITION);
	switch (CInfoInstance::GetInstance()->Get_Stance())
	{
	case STANCE::STEVE:
		m_pModel->Change_AnimationIndex(m_iSteveITransitionIndex.first + m_iAdditionalAnimIndexOffset.first, true, 0.5f);
		break;
	case STANCE::REAPER:
		m_pModel->Change_AnimationIndex(m_iReaperTransitionIndex.first + m_iAdditionalAnimIndexOffset.second, true, 0.2f);
		break;
	default:
		break;
	}
	return S_OK;
}

HRESULT CState_Player_Transition::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CState_Player_Transition::Exit()
{
	Disable_State(TRANSITION);
	return S_OK;
}

HRESULT CState_Player_Transition::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_iSteveITransitionIndex = { 21, 6 };
	m_iReaperTransitionIndex = { 36, 3 };
	STATE_PLAYER_TRANSITION_DESC* pDesc = static_cast<STATE_PLAYER_TRANSITION_DESC*>(pArg);

	return S_OK;
}

CState_Player_Transition* CState_Player_Transition::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_Transition* pInstance = new CState_Player_Transition(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_Transition");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_Transition::Free()
{
	__super::Free();


}

void CState_Player_Transition::Describe_Entity()
{
}
