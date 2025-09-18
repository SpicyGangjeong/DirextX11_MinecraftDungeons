#include "pch.h"
#include "State_Monster_Hurt.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"
#include "Hostile.h"
#include "Layer.h"
#include "Player.h"

CState_Monster_Hurt::CState_Monster_Hurt(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Monster_Basic(pDevice, pContext)
{
}

HRESULT CState_Monster_Hurt::OnAttacked()
{
	if (m_pGameInstance->Key_Down(DIK_EQUALS)) {
		m_pFSM->ChangeState(MONSTER_BASIC_STATE::HURT);
	}
	return S_OK;
}

HRESULT CState_Monster_Hurt::Await()
{
	return S_OK;
}

HRESULT CState_Monster_Hurt::Enter()
{
	m_fAccumulatedTime = 0.008f;
	Enable_State(MONSTER_BASIC_STATE::HURT);
	ChangeAnim();
	GazeTarget();
	return S_OK;
}

HRESULT CState_Monster_Hurt::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	_bool isHover = m_pFSM->IsEnable(MONSTER_BASIC_STATE::HOVER);
	if (true == m_pModel->IsFinishedAnim() && false == (isHover)) {
		m_pFSM->ChangeState(IDLE);
	}
	if (true == isHover) {
		GUI::Text("HOVEr!!!!!!!!");
		m_fAccumulatedTime -= fDeltaTime * fDeltaTime;
		if (m_fAccumulatedTime < 0.f) {
			Disable_State(MONSTER_BASIC_STATE::HOVER);
			m_fAccumulatedTime = 0.f;
		}
		else {
			m_pTransform->AccumulateMomentum(0.1f *
				XMVector3TransformNormal(
					(m_pFSM->IsEnable(MONSTER_BASIC_STATE::KNOCKBACK) ? -1.f : 1.f) *
					XMVector3Normalize(XMVectorSetY(m_pTransform->Get_State(STATE::LOOK), 0.f)),
					XMMatrixRotationX(XMConvertToRadians(-89.f))));
		}
	}
	return S_OK;
}

HRESULT CState_Monster_Hurt::Exit()
{
	Disable_State(MONSTER_BASIC_STATE::HURT | MONSTER_BASIC_STATE::GRAPPLE | MONSTER_BASIC_STATE::KNOCKBACK);
	static_cast<CHostile*>(m_pOwner)->Set_Target(m_pGameInstance->Get_Layer(NEXT_LEVEL, LAYER_PLAYER)->Get_Object<CPlayer>());
	return S_OK;
}

HRESULT CState_Monster_Hurt::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	_float LerpDuration = { 0.1f };
	LerpDuration = { 0.06f };
	m_iCurrentAnimIndex = { 1 };
	m_bLoopAnim = { false };
	State_Skeleton_Hurt_DESC* pDesc = static_cast<State_Skeleton_Hurt_DESC*>(pArg);

	return S_OK;
}

CState_Monster_Hurt* CState_Monster_Hurt::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Monster_Hurt* pInstance = new CState_Monster_Hurt(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Monster_Hurt");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Monster_Hurt::Free()
{
	__super::Free();


}

void CState_Monster_Hurt::Describe_Entity()
{
}

