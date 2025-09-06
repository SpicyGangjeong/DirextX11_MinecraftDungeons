#include "pch.h"
#include "InfoInstance.h"
#include "State_Player_Distortion.h"
#include "Body_Player.h"
#include "ContainerObject.h"

CState_Player_Distortion::CState_Player_Distortion(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Distortion::Await()
{
	return S_OK;
}

HRESULT CState_Player_Distortion::Enter()
{
	Enable_State(DISTORTION);
	switch (CInfoInstance::GetInstance()->Get_Stance())
	{
	case STANCE::STEVE:
		m_pModel->Change_AnimationIndex(m_iSteveDistortionIndex.first + m_iAdditionalAnimIndexOffset.first, true, 0.5f);
		break;
	case STANCE::REAPER:
		m_pModel->Change_AnimationIndex(m_iReaperDistortionIndex.first + m_iAdditionalAnimIndexOffset.second, true, 0.2f);
		break;
	default:
		break;
	}
	return S_OK;
}

HRESULT CState_Player_Distortion::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CState_Player_Distortion::Exit()
{
	Disable_State(DISTORTION);
	return S_OK;
}

HRESULT CState_Player_Distortion::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_iSteveDistortionIndex = { 21, 6 };
	m_iReaperDistortionIndex = { 36, 3 };
	STATE_PLAYER_DISTORTION_DESC* pDesc = static_cast<STATE_PLAYER_DISTORTION_DESC*>(pArg);

	return S_OK;
}

CState_Player_Distortion* CState_Player_Distortion::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_Distortion* pInstance = new CState_Player_Distortion(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_Distortion");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_Distortion::Free()
{
	__super::Free();


}

void CState_Player_Distortion::Describe_Entity()
{
}
