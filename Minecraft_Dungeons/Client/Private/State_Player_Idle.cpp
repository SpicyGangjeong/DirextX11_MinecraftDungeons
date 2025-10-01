#include "pch.h"
#include "State_Player_Idle.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "ShadowClone.h"
#include "InfoInstance.h"
#include "FSM.h"
#include "Player.h"

CState_Player_Idle::CState_Player_Idle(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Idle::OnAttacked()
{
	if (m_pGameInstance->Key_Down(DIK_EQUALS)) {
		m_pFSM->ChangeState(PLAYER_STATE::HURT);
	}
	return S_OK;
}

HRESULT CState_Player_Idle::Await()
{
	return S_OK;
}

HRESULT CState_Player_Idle::Enter()
{
	Enable_State(PLAYER_STATE::IDLE);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Player_Idle::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	return S_OK;
}

void CState_Player_Idle::Key_Input()
{
	if (SUCCEEDED(InputSystem())) {

	}
	else if (SUCCEEDED(InputSkill())) {
		if (*m_pStance == STANCE::REAPER) { // 이거 맞아요? 일단 만들어 붙여 그리고 부숴 // 1. 스킬슬롯 교체 추가할 때를 고려해야함
			if (m_pGameInstance->Key_Down(DIK_SPACE)) {
				m_pFSM->ChangeState(PLAYER_STATE::ROLL);
			}
			else if (m_pGameInstance->Key_Down(DIK_Q)) {
				if (SUCCEEDED(m_pInfoInstance->UseSkill('Q'))) {
					m_pFSM->ChangeState(PLAYER_STATE::DISTORTION);
				}
			}
			else if (m_pGameInstance->Key_Down(DIK_E)) {
				if (SUCCEEDED(m_pInfoInstance->UseSkill('E'))) {
					m_pFSM->ChangeState(PLAYER_STATE::SHADOWDOT);
				}
			}
			else if (m_pGameInstance->Key_Down(DIK_R)) {
				if (SUCCEEDED(m_pInfoInstance->UseSkill('R'))) {
					m_pFSM->ChangeState(PLAYER_STATE::SHADOWTRAP);
				}
			}
			else if (m_pGameInstance->Key_Down(DIK_F)) {
				if (SUCCEEDED(m_pInfoInstance->UseSkill('F'))) {
					m_pFSM->ChangeState(PLAYER_STATE::NIGHTMARE);
				}
			}
			else if (m_pGameInstance->Key_Down(DIK_Z)) {
				if (SUCCEEDED(m_pInfoInstance->UseSkill('Z'))) {
					m_pFSM->ChangeState(PLAYER_STATE::RAGESPEAR);
				}
			}
			else if (m_pGameInstance->Key_Down(DIK_X)) {
				if (SUCCEEDED(m_pInfoInstance->UseSkill('X'))) {
					m_pFSM->ChangeState(PLAYER_STATE::SILENTSMASHER);
				}
			}
			else if (m_pGameInstance->Key_Down(DIK_C)) {
				if (SUCCEEDED(m_pInfoInstance->UseSkill('C'))) {
					m_pFSM->ChangeState(PLAYER_STATE::DANCEOFFURY);
				}
			}
			else if (m_pGameInstance->Key_Down(DIK_V)) {
				if (SUCCEEDED(m_pInfoInstance->UseSkill('V'))) {
					m_pFSM->ChangeState(PLAYER_STATE::GLOWINGBRAND);
				}
			}
			else if (m_pGameInstance->Key_Down(DIK_T)) {
				m_pFSM->ChangeState(PLAYER_STATE::TRANSITION);
			}
			else if (m_pGameInstance->Key_Down(DIK_G)) {
				if (SUCCEEDED(m_pInfoInstance->Use_SuperCadenza())) {
					m_pFSM->ChangeState(PLAYER_STATE::CADENZA);
				}
			}
			else if (m_pGameInstance->Key_Down(DIK_B)) {
				CShadowClone::ShadowClone_DESC Desc{};
				CNavigation* pNavigationCom = m_pOwner->Get_Component<CNavigation>();
				Desc.iCurrentCellIndex = pNavigationCom->Get_CurrentCellIndex();
				Desc.pCells = new vector<CCell*>(*pNavigationCom->Get_CellPtr());
				Desc.matWorld = *m_pTransform->Get_WorldMatrixPtr();
				if (m_pGameInstance->Add_GameObject_ToLayer<CShadowClone>(g_iStaticLevel, CURRENT_LEVEL, LAYER_CLONE, &Desc, m_pOwner)) {
					return;
				}
			}
		}
		else if (*m_pStance == STANCE::STEVE) {
			if (m_pGameInstance->Key_Down(DIK_SPACE)) {
				m_pFSM->ChangeState(PLAYER_STATE::ROLL);
			}
			else if (m_pGameInstance->Key_Down(DIK_Q)) {
				if (SUCCEEDED(m_pInfoInstance->UseSkill('Q'))) {
					m_pFSM->ChangeState(PLAYER_STATE::SETBLOCK);
				}
			}
			else if (m_pGameInstance->Key_Down(DIK_E)) {
				if (SUCCEEDED(m_pInfoInstance->UseSkill('E'))) {
					if (m_pFSM->IsEnable(PLAYER_STATE::TNT)) {
						LookAtMousePos();
						static_cast<CPlayer*>(m_pOwner)->ThrowTNT();
					}
					else {
						m_pFSM->Enable_State(PLAYER_STATE::TNT);
						static_cast<CPlayer*>(m_pOwner)->EquipTNT();
					}
				}
				else {
					if (m_pFSM->IsEnable(PLAYER_STATE::TNT)) {
						LookAtMousePos();
						static_cast<CPlayer*>(m_pOwner)->ThrowTNT();
					}
				}
			}
			else if (m_pGameInstance->Key_Down(DIK_R)) {

			}
			else if (m_pGameInstance->Key_Down(DIK_F)) {

			}
			else if (m_pGameInstance->Key_Down(DIK_Z)) {

			}
			else if (m_pGameInstance->Key_Down(DIK_X)) {

			}
			else if (m_pGameInstance->Key_Down(DIK_C)) {

			}
			else if (m_pGameInstance->Key_Down(DIK_V)) {

			} else if (m_pGameInstance->Key_Down(DIK_T)) {
				m_pFSM->ChangeState(PLAYER_STATE::TRANSITION);
			}
			else if (m_pGameInstance->Key_Down(DIK_G)) {
				if (SUCCEEDED(m_pInfoInstance->Use_SuperCadenza())) {
					m_pInfoInstance->Change_Stance();
					m_pFSM->ChangeState(PLAYER_STATE::CADENZA);
				}
			}
			else if (m_pGameInstance->Key_Down(DIK_B)) {
				CShadowClone::ShadowClone_DESC Desc{};
				CNavigation* pNavigationCom = m_pOwner->Get_Component<CNavigation>();
				Desc.iCurrentCellIndex = pNavigationCom->Get_CurrentCellIndex();
				Desc.pCells = new vector<CCell*>(*pNavigationCom->Get_CellPtr());
				Desc.matWorld = *m_pTransform->Get_WorldMatrixPtr();
				if (m_pGameInstance->Add_GameObject_ToLayer<CShadowClone>(g_iStaticLevel, CURRENT_LEVEL, LAYER_CLONE, &Desc, m_pOwner)) {
					return;
				}
			}
		}
	}
	else if (SUCCEEDED(InputAttack())) {
		m_pFSM->ChangeState(PLAYER_STATE::ATTACK);
	}
	else if (SUCCEEDED(InputRun())) {
		m_pFSM->ChangeState(PLAYER_STATE::RUN);
	}
	else {

	}
}

HRESULT CState_Player_Idle::Exit()
{
	Disable_State(PLAYER_STATE::IDLE);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;
	return S_OK;
}

HRESULT CState_Player_Idle::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.06f, 0.5f };
	m_bLoopAnim = { true, true };
	m_iAdditionalAnimIndexMax = { 0, 0 };
	m_iSteveAnimStartIndex = { 12, m_iAdditionalAnimIndexMax.second };
	m_iReaperAnimStartIndex = { 8, m_iAdditionalAnimIndexMax.first };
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

