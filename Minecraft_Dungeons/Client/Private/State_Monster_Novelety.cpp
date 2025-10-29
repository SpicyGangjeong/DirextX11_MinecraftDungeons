#include "pch.h"
#include "State_Monster_Novelety.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSMPart.h"

CState_Monster_Novelety::CState_Monster_Novelety(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Monster_Basic(pDevice, pContext)
{
}

HRESULT CState_Monster_Novelety::OnAttacked()
{
	if (m_pGameInstance->Key_Down(DIK_EQUALS)) {
		m_pFSM->ChangeState(MONSTER_BASIC_STATE::HURT);
	}
	return S_OK;
}

HRESULT CState_Monster_Novelety::Await()
{
	return S_OK;
}

HRESULT CState_Monster_Novelety::Enter()
{
	Enable_State(MONSTER_BASIC_STATE::NOVELTY);
	ChangeAnim();
	return S_OK;
}

HRESULT CState_Monster_Novelety::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	if (true == m_pModel->IsFinishedAnim()) {
		m_pFSM->ChangeState(CState_Monster_Basic::IDLE);
	}
	return S_OK;
}
HRESULT CState_Monster_Novelety::Exit()
{
	Disable_State(MONSTER_BASIC_STATE::NOVELTY);
	return S_OK;
}

HRESULT CState_Monster_Novelety::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (true == m_pModel->IsFinishedAnim()) {
		m_pFSM->ChangeState(IDLE);
	}
	STATE_MONSTER_NOVELTY_DESC* pDesc = static_cast<STATE_MONSTER_NOVELTY_DESC*>(pArg);

	return S_OK;
}

CState_Monster_Novelety* CState_Monster_Novelety::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Monster_Novelety* pInstance = new CState_Monster_Novelety(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Monster_Novelety");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Monster_Novelety::Free()
{
	__super::Free();


}

void CState_Monster_Novelety::Describe_Entity()
{
}

