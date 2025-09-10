#include "pch.h"

#include "FSM.h"
#include "State.h"


CFSM::CFSM(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CPartObject(pDevice, pContext)
{
}

CFSM::CFSM(const CFSM& rhs)
	:CPartObject(rhs)
{
}

void CFSM::ChangeState(size_t iHashState)
{
	if (nullptr != m_pCurrentState){
		if (IsEnable(iHashState)){
			return;
		}
		m_pCurrentState->Exit();
		m_pCurrentState->Await();
		SAFE_RELEASE(m_pCurrentState);
	}
	m_pCurrentState = (m_pStates)->at(iHashState);
	SAFE_ADDREF(m_pCurrentState);
	m_pCurrentState->Enter();
}
void CFSM::Priority_Update(_float fTimeDelta)
{
}
void CFSM::Update(_float fDeltaTime)
{
	GUI::Text("%llu", *m_pStateMask);
	if (nullptr != m_pCurrentState)
	{
		m_pCurrentState->Update(fDeltaTime);
	}
}

void CFSM::Late_Update(_float fTimeDelta)
{
}

HRESULT CFSM::Render()
{
	return S_OK;
}

HRESULT CFSM::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CFSM::Initialize(void* pArg)
{

	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	FSM_DESC* pDesc = static_cast<FSM_DESC*> (pArg);
	m_pStates = pDesc->pStates; // &(nullptr)에 대한 포인터임, CFSM의 이니셜라이즈가 불린 이후에 스테이츠가 해당 주소로 들어옴
	m_pStateMask = pDesc->stateMask;
	m_pParentTransformCom = pDesc->pParentTransform;

	return S_OK;
}

HRESULT CFSM::Bind_ShaderResources()
{
	return S_OK;
}

CFSM* CFSM::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CFSM* pInstance = new CFSM(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Create : CFSM");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CFSM* CFSM::Clone(void* pArg, CGameObject* pOwner)
{
	CFSM* pInstance = new CFSM(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CFSM");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CFSM::Free()
{
	__super::Free();

	if (nullptr != m_pStates) {

		SAFE_RELEASE(m_pCurrentState);

		unordered_map<size_t, class CState*>::iterator iter = (m_pStates)->begin();
		for (; iter != (m_pStates)->end(); ++iter) {
			SAFE_RELEASE(iter->second);
		}
		m_pStates = nullptr;
	}
}

void CFSM::Describe_Entity()
{
}
