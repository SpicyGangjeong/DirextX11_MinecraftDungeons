#include "pch.h"
#include "State_Player.h"
#include "InfoInstance.h"
#include "Body_Reaper.h"
#include "Body_Steve.h"
#include "ContainerObject.h"
#include "FSM.h"


CState_Player::CState_Player(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState(pDevice, pContext),
	m_pInfoInstance(CInfoInstance::GetInstance())
{
	SAFE_ADDREF(m_pInfoInstance);
}

HRESULT CState_Player::Update(_float fTimeDelta)
{
	//DAMAGE
	//KEY
	if (FAILED(OnAttacked())) {
		return E_FAIL;
	}
	Key_Input();
	//
	return S_OK;
}

void CState_Player::LookAtMousePos()
{
	m_pInfoInstance->PickCells(m_pGameInstance->Get_Transform_Matrix(D3DTS::VIEW));
	_vector vDir = XMVectorSetY(XMLoadFloat4(m_pInfoInstance->Get_BeforeMousePickedCellPos()), XMVectorGetY(m_pTransform->Get_State(STATE::POSITION)));
	m_pTransform->LookAt(XMVectorSetW(vDir, 1.f));
}

HRESULT CState_Player::InputSystem()
{
	if (m_pGameInstance->Key_Down(DIK_1)
		|| m_pGameInstance->Key_Down(DIK_2)
		|| m_pGameInstance->Key_Down(DIK_3)
		|| m_pGameInstance->Key_Down(DIK_4)
		|| m_pGameInstance->Key_Down(DIK_5)
		|| m_pGameInstance->Key_Down(DIK_6)) 
	{
		return S_OK;
	}
	return E_FAIL;
}

HRESULT CState_Player::InputSkill()
{
	if (m_pGameInstance->Key_Down(DIK_SPACE)
		|| m_pGameInstance->Key_Down(DIK_Q)
		|| m_pGameInstance->Key_Down(DIK_E)
		|| m_pGameInstance->Key_Down(DIK_R)
		|| m_pGameInstance->Key_Down(DIK_F)
		|| m_pGameInstance->Key_Down(DIK_Z)
		|| m_pGameInstance->Key_Down(DIK_X)
		|| m_pGameInstance->Key_Down(DIK_C)
		|| m_pGameInstance->Key_Down(DIK_V)
		|| m_pGameInstance->Key_Down(DIK_T)
		|| m_pGameInstance->Key_Down(DIK_G)
		|| m_pGameInstance->Key_Down(DIK_B))
	{
		return S_OK;
	}
	return E_FAIL;
}

HRESULT CState_Player::InputAttack()
{
	if (m_pGameInstance->Mouse_Pressing(DIM_LBUTTON))
	{
		return S_OK;
	}
	return E_FAIL;
}

HRESULT CState_Player::InputRun()
{
	if (m_pGameInstance->Mouse_Pressing(DIM_RBUTTON))
	{
		return S_OK;
	}
	return E_FAIL;
}

void CState_Player::IncreaseAnimIndexOffset()
{
	if (++m_iAdditionalAnimIndexOffset.first == m_iAdditionalAnimIndexMax.first) {
		m_iAdditionalAnimIndexOffset.first = 0;
	}
	if (++m_iAdditionalAnimIndexOffset.second == m_iAdditionalAnimIndexMax.second) {
		m_iAdditionalAnimIndexOffset.second = 0;
	}
}

void CState_Player::ChangeAnim()
{
	switch (*m_pStance)
	{
	case STANCE::STEVE:
		m_pModels[ENUM_CLASS(STANCE::STEVE)]->Change_AnimationIndex(m_iSteveAnimStartIndex.first + m_iAdditionalAnimIndexOffset.first, m_bLoopAnim.first, m_fAnimLerpDuration.first);
		break;
	case STANCE::REAPER:
		m_pModels[ENUM_CLASS(STANCE::REAPER)]->Change_AnimationIndex(m_iReaperAnimStartIndex.first + m_iAdditionalAnimIndexOffset.second, m_bLoopAnim.second, m_fAnimLerpDuration.second);
		break;
	default:
		break;
	}
}

HRESULT CState_Player::Initialize(void* pArg)
{
	m_pStance = m_pInfoInstance->Get_StancePtr();
	STATE_PLAYER_DESC* pDesc = static_cast<STATE_PLAYER_DESC*>(pArg);
	m_pStateMask = pDesc->stateMask;
	m_pOwner = pDesc->pOwner;
	m_pFSM = m_pOwner->Find_PartObject<CFSM>("FSM");
	{
		CBody_Reaper* m_pBodyReaper = m_pOwner->Find_PartObject<CBody_Reaper>("Body_Reaper");
		m_pModels[ENUM_CLASS(STANCE::REAPER)] = m_pBodyReaper->Get_Component<CModel>();
	}
	{
		CBody_Steve* m_pBodySteve = m_pOwner->Find_PartObject<CBody_Steve>("Body_Steve");
		m_pModels[ENUM_CLASS(STANCE::STEVE)] = m_pBodySteve->Get_Component<CModel>();
	}
	m_pTransform = m_pOwner->Get_Component<CTransform>();
	return S_OK;
}

void CState_Player::Free()
{
	__super::Free();


	SAFE_RELEASE(m_pInfoInstance);
}
