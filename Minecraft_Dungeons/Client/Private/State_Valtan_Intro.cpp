#include "pch.h"
#include "State_Valtan_Intro.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "CamPosition_Cinematic.h"
#include "FSM.h"

CState_Valtan_Intro::CState_Valtan_Intro(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Valtan(pDevice, pContext)
{
}

HRESULT CState_Valtan_Intro::OnAttacked()
{
	return S_OK;
}

HRESULT CState_Valtan_Intro::Await()
{
	return S_OK;
}

HRESULT CState_Valtan_Intro::Enter()
{
	Enable_State(m_eStateType);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Valtan_Intro::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pCamFollowCinematic->IsFinishedLerp()) {
		switch (m_iValtanIntroSequence)
		{
		case 0:
			break;
		case 1:
			break;
		case 2:
			break;
		default:
			break;
		}
	}
	return S_OK;
}


HRESULT CState_Valtan_Intro::Exit()
{
	Disable_State(m_eStateType);
	return S_OK;
}


void CState_Valtan_Intro::Ready_CameraAnim(CCamPosition_Cinematic* pCamFollowCinematic)
{
	m_pCamFollowCinematic = pCamFollowCinematic;
}


HRESULT CState_Valtan_Intro::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	State_Valtan_Intro_DESC* pDesc = static_cast<State_Valtan_Intro_DESC*>(pArg);
	return S_OK;
}

CState_Valtan_Intro* CState_Valtan_Intro::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Valtan_Intro* pInstance = new CState_Valtan_Intro(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Valtan_Intro");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Valtan_Intro::Free()
{
	__super::Free();


}

void CState_Valtan_Intro::Describe_Entity()
{
}

