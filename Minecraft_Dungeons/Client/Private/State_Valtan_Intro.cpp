#include "pch.h"
#include "State_Valtan_Intro.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "CamPosition_Cinematic.h"
#include "FSMPart.h"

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

	m_pGameInstance->Sound_StopAll();
	_uint iSound = SOUND::SD_KIND::BGM_VALTAN_INTRO;
	m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::BGM, true, false, 1.f);
	return S_OK;
}

HRESULT CState_Valtan_Intro::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (false == m_bCameraBinded) {
		m_bCameraBinded = true;
		m_pGameInstance->Bind_Camera(CURRENT_LEVEL, TEXT("CAM_CINEMATIC_VALTAN_INTRO"), true);
		Valtan_CinematicIntro_Zero();
	}
	//GUI::Text("Going to %d Level", m_iValtanIntroSequence);
	if (true == m_pCamFollowCinematic->IsFinishedLerp()) {
		switch (m_iValtanIntroSequence)
		{
		case 1:
			Valtan_CinematicIntro_One();
			break;
		case 2:
			Valtan_CinematicIntro_Two();
			break;
		case 3:
			Valtan_CinematicIntro_Three();
			break;
		case 4:
			Valtan_CinematicIntro_Four();
			break;
		case 5:
			Valtan_CinematicIntro_Five();
			break;
		case 6:
			m_pGameInstance->Bind_Camera(CURRENT_LEVEL, TEXT("CAM_TOPVIEW"), true);
			m_pFSM->ChangeState(VALTAN_STATE::IDLE);
			break;
		default:
			break;
		}
	}
	if (m_pGameInstance->Key_Down(DIK_SPACE)) {
		m_pGameInstance->Bind_Camera(CURRENT_LEVEL, TEXT("CAM_TOPVIEW"), true);
		m_pFSM->ChangeState(VALTAN_STATE::IDLE);
	}
	return S_OK;
}


HRESULT CState_Valtan_Intro::Exit()
{
	Disable_State(m_eStateType);
	m_pGameInstance->Sound_StopAll();
	_uint iSound = SOUND::SD_KIND::BGM_VALTAN_MAIN;
	m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::BGM, true, false, 0.3f);
	return S_OK;
}


void CState_Valtan_Intro::Ready_CameraAnim(CCamPosition_Cinematic* pCamFollowCinematic)
{
	m_pCamFollowCinematic = pCamFollowCinematic;
}


void CState_Valtan_Intro::Valtan_CinematicIntro_Zero()
{
	m_iValtanIntroSequence = 1;
	CCamPosition_Cinematic::CAMERAPOSITION_CINEMATIC_DESC Desc{};
	Desc.fMaxAccumulateTime = 4.f;
	Desc.NextTargetMatrix = {};
	_float4x4 fMatStart = {};
	_float4x4 fMatEnd = {};
	Desc.NextTargetMatrix = &fMatEnd;
	Desc.StartTargetMatrix = &fMatStart;
	{
		_matrix matStart = XMMatrixTranslationFromVector(m_pGameInstance->Get_CamXMPosition());
		XMStoreFloat4x4(&fMatStart, matStart);
	}
	{
		_vector vLook = m_pTransform->Get_State(STATE::LOOK);
		_matrix matEnd = XMMatrixTranslationFromVector(XMLoadFloat4(m_pTargetPos) +
			XMVectorSet(0.f, 10.f, 0.f, 0.f) + (vLook * 10.f));
		XMStoreFloat4x4(&fMatEnd, matEnd);
	}

	m_pCamFollowCinematic->Set_NextTargetMatrix(Desc);
}

void CState_Valtan_Intro::Valtan_CinematicIntro_One()
{
	m_iValtanIntroSequence = 2;
	CCamPosition_Cinematic::CAMERAPOSITION_CINEMATIC_DESC Desc{};
	Desc.fMaxAccumulateTime = 2.f;
	Desc.NextTargetMatrix = {};
	_float4x4 fMatStart = {};
	_float4x4 fMatEnd = {};
	Desc.NextTargetMatrix = &fMatEnd;
	Desc.StartTargetMatrix = &fMatStart;
	{
		_vector vLook = m_pTransform->Get_State(STATE::LOOK);
		_matrix matStart = XMMatrixTranslationFromVector(XMLoadFloat4(m_pTargetPos) +
			XMVectorSet(0.f, 10.f, 0.f, 0.f) + (vLook * 10.f));
		XMStoreFloat4x4(&fMatStart, matStart);
	}
	{
		_vector vLook = m_pTransform->Get_State(STATE::LOOK);
		_matrix matEnd = XMMatrixTranslationFromVector(m_pTransform->Get_State(STATE::POSITION) +
			XMVectorSet(0.f, 10.f, 0.f, 0.f) + (vLook * 10.f));
		XMStoreFloat4x4(&fMatEnd, matEnd);
	}

	m_pCamFollowCinematic->Set_NextTargetMatrix(Desc);
}

void CState_Valtan_Intro::Valtan_CinematicIntro_Two()
{
	m_iValtanIntroSequence = 3;
	CCamPosition_Cinematic::CAMERAPOSITION_CINEMATIC_DESC Desc{};
	Desc.fMaxAccumulateTime = 1.5f;
	Desc.NextTargetMatrix = {};
	_float4x4 fMatStart = {};
	_float4x4 fMatEnd = {};
	Desc.NextTargetMatrix = &fMatEnd;
	Desc.StartTargetMatrix = &fMatStart;
	{
		_vector vLook = m_pTransform->Get_State(STATE::LOOK);
		_matrix matStart = XMMatrixTranslationFromVector(m_pTransform->Get_State(STATE::POSITION) + 
			XMVectorSet(0.f, 10.f, 0.f, 0.f) + (vLook * 10.f));
		XMStoreFloat4x4(&fMatStart, matStart);
	}
	{
		_vector vRU = XMVector3Normalize(m_pTransform->Get_State(STATE::RIGHT) + m_pTransform->Get_State(STATE::UP));
		_matrix matEnd = XMMatrixTranslationFromVector(m_pTransform->Get_State(STATE::POSITION) +
			XMVectorSet(0.f, 10.f, 0.f, 0.f) + (vRU * 10.f));
		XMStoreFloat4x4(&fMatEnd, matEnd);
	}

	m_pCamFollowCinematic->Set_NextTargetMatrix(Desc);
}

void CState_Valtan_Intro::Valtan_CinematicIntro_Three()
{
	m_iValtanIntroSequence = 4;
	CCamPosition_Cinematic::CAMERAPOSITION_CINEMATIC_DESC Desc{};
	Desc.fMaxAccumulateTime = 1.5f;
	Desc.NextTargetMatrix = {};
	_float4x4 fMatStart = {};
	_float4x4 fMatEnd = {};
	Desc.NextTargetMatrix = &fMatEnd;
	Desc.StartTargetMatrix = &fMatStart;
	{
		_vector vRU = XMVector3Normalize(m_pTransform->Get_State(STATE::RIGHT) + m_pTransform->Get_State(STATE::UP));
		_matrix matStart = XMMatrixTranslationFromVector(m_pTransform->Get_State(STATE::POSITION) +
			XMVectorSet(0.f, 10.f, 0.f, 0.f) + (vRU * 10.f));
		XMStoreFloat4x4(&fMatStart, matStart);
	}
	{
		_vector vLB = XMVector3Normalize(-m_pTransform->Get_State(STATE::RIGHT) + -m_pTransform->Get_State(STATE::LOOK));
		_matrix matEnd = XMMatrixTranslationFromVector(m_pTransform->Get_State(STATE::POSITION) +
			XMVectorSet(0.f, 10.f, 0.f, 0.f) + (vLB * 10.f));
		XMStoreFloat4x4(&fMatEnd, matEnd);
	}

	m_pCamFollowCinematic->Set_NextTargetMatrix(Desc);
}

void CState_Valtan_Intro::Valtan_CinematicIntro_Four()
{
	m_iValtanIntroSequence = 5;
	CCamPosition_Cinematic::CAMERAPOSITION_CINEMATIC_DESC Desc{};
	Desc.fMaxAccumulateTime = 1.5f;
	Desc.NextTargetMatrix = {};
	_float4x4 fMatStart = {};
	_float4x4 fMatEnd = {};
	Desc.NextTargetMatrix = &fMatEnd;
	Desc.StartTargetMatrix = &fMatStart;
	{
		_vector vLB = XMVector3Normalize(-m_pTransform->Get_State(STATE::RIGHT) + -m_pTransform->Get_State(STATE::LOOK));
		_matrix matStart = XMMatrixTranslationFromVector(m_pTransform->Get_State(STATE::POSITION) +
			XMVectorSet(0.f, 10.f, 0.f, 0.f) + (vLB * 10.f));
		XMStoreFloat4x4(&fMatStart, matStart);
	}
	{
		_vector vLook= XMVector3Normalize(m_pTransform->Get_State(STATE::LOOK));
		_matrix matEnd = XMMatrixTranslationFromVector(m_pTransform->Get_State(STATE::POSITION) +
			XMVectorSet(0.f, 10.f, 0.f, 0.f) + (vLook * 15.f));
		XMStoreFloat4x4(&fMatEnd, matEnd);
	}

	m_pCamFollowCinematic->Set_NextTargetMatrix(Desc);
}

void CState_Valtan_Intro::Valtan_CinematicIntro_Five()
{
	m_iValtanIntroSequence = 6;
	CCamPosition_Cinematic::CAMERAPOSITION_CINEMATIC_DESC Desc{};
	Desc.fMaxAccumulateTime = 3.f;
	Desc.NextTargetMatrix = {};
	_float4x4 fMatStart = {};
	_float4x4 fMatEnd = {};
	Desc.NextTargetMatrix = &fMatEnd;
	Desc.StartTargetMatrix = &fMatStart;
	{
		_vector vLook = XMVector3Normalize(m_pTransform->Get_State(STATE::LOOK));
		_matrix matStart = XMMatrixTranslationFromVector(m_pTransform->Get_State(STATE::POSITION) +
			XMVectorSet(0.f, 10.f, 0.f, 0.f) + (vLook * 15.f));
		XMStoreFloat4x4(&fMatStart, matStart);
	}
	{
		_vector vLook = m_pTransform->Get_State(STATE::LOOK);
		_matrix matEnd = XMMatrixTranslationFromVector(XMLoadFloat4(m_pTargetPos) +
			XMVectorSet(0.f, 10.f, 0.f, 0.f) + (vLook * 10.f));
		XMStoreFloat4x4(&fMatEnd, matEnd);
	}

	m_pCamFollowCinematic->Set_NextTargetMatrix(Desc);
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

