#include "pch.h"
#include "State_ShadowClone.h"
#include "ContainerObject.h"
#include "InfoInstance.h"
#include "FSMPart.h"


CState_ShadowClone::CState_ShadowClone(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CState(pDevice, pContext),
	m_pInfoInstance(CInfoInstance::GetInstance())
{
	SAFE_ADDREF(m_pInfoInstance);
}

HRESULT CState_ShadowClone::Update(_float fTimeDelta)
{
	//DAMAGE
	if (FAILED(OnDamaged())) {
		return E_FAIL;
	}
	//KEY
	if (FAILED(OnAttacked())) {
		return E_FAIL;
	}
	//
	return S_OK;
}

HRESULT CState_ShadowClone::OnDead()
{
	return S_OK;
}
HRESULT CState_ShadowClone::InputSkill()
{
	if (m_pGameInstance->Key_Down(DIK_Z)
		|| m_pGameInstance->Key_Down(DIK_X)
		|| m_pGameInstance->Key_Down(DIK_C)
		|| m_pGameInstance->Key_Down(DIK_V))
	{
		return S_OK;
	}
	return E_FAIL;
}
HRESULT CState_ShadowClone::OnDamaged()
{
	return S_OK;
}

void CState_ShadowClone::LookAtMousePos()
{
	m_pInfoInstance->PickCells(m_pGameInstance->Get_Transform_Matrix(D3DTS::VIEW));
	_vector vDir = XMVectorSetY(XMLoadFloat4(m_pInfoInstance->Get_BeforeMousePickedCellPos()), XMVectorGetY(m_pTransform->Get_State(STATE::POSITION)));
	m_pTransform->LookAt(XMVectorSetW(vDir, 1.f));
}

void CState_ShadowClone::ChangeAnim()
{
	m_pModel->Change_AnimationIndex(m_iAnimStartIndex, m_bLoopAnim, m_fAnimLerpDuration);
}

void CState_ShadowClone::KeyInput()
{
	if (SUCCEEDED(InputSkill())) {
		ProcessSkill();
	}
}

void CState_ShadowClone::ProcessSkill()
{
	if (m_pGameInstance->Key_Down(DIK_Z)) {
		m_pFSM->ChangeState(SHADOWCLONE_STATE::RAGESPEAR);
	}
	else if (m_pGameInstance->Key_Down(DIK_X)) {
		m_pFSM->ChangeState(SHADOWCLONE_STATE::SILENTSMASHER);
	}
	else if (m_pGameInstance->Key_Down(DIK_C)) {
		m_pFSM->ChangeState(SHADOWCLONE_STATE::DANCEOFFURY);
	}
	else if (m_pGameInstance->Key_Down(DIK_V)) {
		m_pFSM->ChangeState(SHADOWCLONE_STATE::GLOWINGBRAND);
	}
}

HRESULT CState_ShadowClone::Initialize(void* pArg)
{
	State_ShadowClone_DESC* pDesc = static_cast<State_ShadowClone_DESC*>(pArg);
	m_pStateMask = pDesc->stateMask;
	m_pOwner = pDesc->pOwner;
	m_pTransform = m_pOwner->Find_Component<CTransform>("Main_CTransform");
	m_pFSM = m_pOwner->Find_PartObject<CFSMPart>("FSM");
	m_fAnimLerpDuration = pDesc->fAnimLerpDuration;
	m_iAnimStartIndex = pDesc->iAnimStartIndex;
	m_bLoopAnim = pDesc->bLoopAnim;
	m_pModel = pDesc->pModel;
	m_eState = pDesc->eStateType;
	return S_OK;
}

void CState_ShadowClone::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pInfoInstance);
}

void CState_ShadowClone::Describe_Entity()
{
}
