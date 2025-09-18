#include "pch.h"
#include "State_Skeleton_Hurt.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSM.h"
#include "Hostile.h"
#include "Layer.h"
#include "Player.h"

CState_Skeleton_Hurt::CState_Skeleton_Hurt(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState_Skeleton(pDevice, pContext)
{
}

HRESULT CState_Skeleton_Hurt::OnAttacked()
{
	if (m_pGameInstance->Key_Down(DIK_EQUALS)) {
		m_pFSM->ChangeState(Skeleton_STATE::HURT);
	}
	return S_OK;
}

HRESULT CState_Skeleton_Hurt::Await()
{
	return S_OK;
}

HRESULT CState_Skeleton_Hurt::Enter()
{
	m_fAccumulatedTime = 0.008f;
	Enable_State(Skeleton_STATE::HURT);
	ChangeAnim();
	GazeTarget();
	return S_OK;
}

HRESULT CState_Skeleton_Hurt::Update(_float fDeltaTime)
{
	if (FAILED(__super::Update(fDeltaTime))) {
		return E_FAIL;
	}
	_bool isHover = m_pFSM->IsEnable(Skeleton_STATE::HOVER);
	if (true == m_pModel->IsFinishedAnim() && false == (isHover)) {
		m_pFSM->ChangeState(IDLE);
	}
	if (true == isHover) {
		GUI::Text("HOVEr!!!!!!!!");
		m_fAccumulatedTime -= fDeltaTime * fDeltaTime;
		if (m_fAccumulatedTime < 0.f) {
			Disable_State(Skeleton_STATE::HOVER);
			m_fAccumulatedTime = 0.f;
		}
		else {
			m_pTransform->AccumulateMomentum(0.1f *
				XMVector3TransformNormal(
					(m_pFSM->IsEnable(Skeleton_STATE::KNOCKBACK) ? -1.f : 1.f) *
					XMVector3Normalize(XMVectorSetY(m_pTransform->Get_State(STATE::LOOK), 0.f)),
					XMMatrixRotationX(XMConvertToRadians(-89.f))));
		}
	}
	return S_OK;
}

HRESULT CState_Skeleton_Hurt::Exit()
{
	Disable_State(Skeleton_STATE::HURT | Skeleton_STATE::GRAPPLE | Skeleton_STATE::KNOCKBACK);
	static_cast<CHostile*>(m_pOwner)->Set_Target(m_pGameInstance->Get_Layer(NEXT_LEVEL, LAYER_PLAYER)->Get_Object<CPlayer>());
	return S_OK;
}

HRESULT CState_Skeleton_Hurt::Initialize(void* pArg)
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

CState_Skeleton_Hurt* CState_Skeleton_Hurt::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg)
{
	CState_Skeleton_Hurt* pInstance = new CState_Skeleton_Hurt(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CState_Skeleton_Hurt");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CState_Skeleton_Hurt::Free()
{
	__super::Free();


}

void CState_Skeleton_Hurt::Describe_Entity()
{
}

