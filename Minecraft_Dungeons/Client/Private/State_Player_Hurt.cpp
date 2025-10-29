#include "pch.h"
#include "State_Player_Hurt.h"
#include "Body_Reaper.h"
#include "ContainerObject.h"
#include "FSMPart.h"
#include "InfoInstance.h"
#include "EffectGroup_Player_Attacked.h"


CState_Player_Hurt::CState_Player_Hurt(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Player(pDevice, pContext)
{
}

HRESULT CState_Player_Hurt::OnAttacked()
{
	return S_OK;
}
HRESULT CState_Player_Hurt::Await()
{
	return S_OK;
}

HRESULT CState_Player_Hurt::Enter()
{
	Enable_State(PLAYER_STATE::HURT);
	ChangeAnim();
	CEffectGroup::EFFECTGROUP_DESC Desc{};
	Desc.fAnimDuration = Desc.fMaximumLifeTime = 0.5f;
	Desc.fPlaySpeed = 1.f;
	Desc.vEulerRadian = { 0.f, 0.f, 0.f };
	Desc.vScale = { 1.f, 1.f, 1.f };
	XMStoreFloat3(&Desc.vTranslation, m_pTransform->Get_State(STATE::POSITION));
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Player_Attacked>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, m_pOwner))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CState_Player_Hurt::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModels[ENUM_CLASS(*m_pStance)]->IsFinishedAnim()) {
		m_pFSM->ChangeState(IDLE);
	}

	return S_OK;
}

void CState_Player_Hurt::Key_Input()
{
	if (SUCCEEDED(InputSystem())) {

	}
	//else if (SUCCEEDED(InputSkill())) {
	//	if (true == (m_pModels[ENUM_CLASS(*m_pStance)]->IsFinishedAnim())) {
	//		m_pModels[ENUM_CLASS(*m_pStance)]->RefreshAnim();
	//		IncreaseAnimIndexOffset();
	//		ChangeAnim();
	//	}
	//}
	//else if (true == (m_pModels[ENUM_CLASS(*m_pStance)]->IsFinishedAnim())) {
	//	if (SUCCEEDED(InputAttack())) {
	//		m_pFSM->ChangeState(PLAYER_STATE::ATTACK);
	//	}
	//	else if (SUCCEEDED(InputRun())) {
	//		m_pFSM->ChangeState(PLAYER_STATE::RUN);
	//	}
	//	else {
	//		m_pFSM->ChangeState(PLAYER_STATE::IDLE);
	//	}
	//}
}

HRESULT CState_Player_Hurt::Exit()
{
	Disable_State(PLAYER_STATE::HURT);
	m_iAdditionalAnimIndexOffset.first = 0;
	m_iAdditionalAnimIndexOffset.second = 0;
	return S_OK;
}

HRESULT CState_Player_Hurt::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_fAnimLerpDuration = { 0.2f, 0.f };
	m_bLoopAnim = { false, false };
	m_iAdditionalAnimIndexMax = { 0, 1 };
	m_iSteveAnimStartIndex = { 9, m_iAdditionalAnimIndexMax.second };
	m_iReaperAnimStartIndex = { 4, m_iAdditionalAnimIndexMax.first };
	State_Player_Hurt_DESC* pDesc = static_cast<State_Player_Hurt_DESC*>(pArg);

	return S_OK;
}

CState_Player_Hurt* CState_Player_Hurt::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Player_Hurt* pInstance = new CState_Player_Hurt(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Player_Hurt");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Player_Hurt::Free()
{
	__super::Free();


}

void CState_Player_Hurt::Describe_Entity()
{
}
