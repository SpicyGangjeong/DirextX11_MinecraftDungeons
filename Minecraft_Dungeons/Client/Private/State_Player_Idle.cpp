#include "pch.h"
#include "InfoInstance.h"
#include "State_Player_Idle.h"
#include "Body_Player.h"
#include "ContainerObject.h"

CState_Player_Idle::CState_Player_Idle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Idle::Await()
{
	return S_OK;
}

HRESULT CState_Player_Idle::Enter()
{
	Enable_State(IDLE);
	switch (CInfoInstance::GetInstance()->Get_Stance())
	{
	case STANCE::STEVE:
		m_pModel->Change_AnimationIndex(m_iSteveIdleIndex.first + m_iAdditionalAnimIndexOffset.first , true, 0.5f);
		break;
	case STANCE::REAPER:
		m_pModel->Change_AnimationIndex(m_iReaperIdleIndex.first + m_iAdditionalAnimIndexOffset.second, true, 0.2f);
		break;
	default:
		break;
	}
	return S_OK;
}

HRESULT CState_Player_Idle::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CState_Player_Idle::Exit()
{
	Disable_State(IDLE);
	return S_OK;
}

HRESULT CState_Player_Idle::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_iAdditionalAnimIndexMax = { 6, 3 };
	m_iSteveIdleIndex = { 21, m_iAdditionalAnimIndexMax.second };
	m_iReaperIdleIndex = { 36, m_iAdditionalAnimIndexMax.first };
	STATE_PLAYER_IDLE_DESC* pDesc = static_cast<STATE_PLAYER_IDLE_DESC*>(pArg);

	return S_OK;
}

CState_Player_Idle* CState_Player_Idle::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_Idle* pInstance = new CState_Player_Idle(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_Idle");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_Idle::Free()
{
	__super::Free();


}

void CState_Player_Idle::Describe_Entity()
{
}
