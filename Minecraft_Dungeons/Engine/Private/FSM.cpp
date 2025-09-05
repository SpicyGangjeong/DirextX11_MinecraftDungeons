#include "pch.h"

#include "FSM.h"
#include "State.h"


FSM::CFSM::CFSM(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CPartObject(pDevice, pContext)
{
}

FSM::CFSM::CFSM(const FSM::CFSM& rhs)
	:CPartObject(rhs)
{
}

void FSM::CFSM::ChangeState(size_t iHashState)
{
	if (nullptr != m_pCurrentState){
		m_pCurrentState->Exit();
		SAFE_RELEASE(m_pCurrentState);
	}
	SAFE_ADDREF(m_pCurrentState);
	m_pCurrentState = m_pStates->at(iHashState);
	m_pCurrentState->Enter();
}
void FSM::CFSM::Priority_Update(_float fTimeDelta)
{
}
void FSM::CFSM::Update(_float fDeltaTime)
{
	if (nullptr != m_pCurrentState)
	{
		m_pCurrentState->Update(fDeltaTime);
	}
}

void FSM::CFSM::Late_Update(_float fTimeDelta)
{
}

HRESULT FSM::CFSM::Render()
{
	return S_OK;
}

HRESULT FSM::CFSM::Initialize_Prototype()
{
	return S_OK;
}

HRESULT FSM::CFSM::Initialize(void* pArg)
{
	FSM_DESC* pDesc = static_cast<FSM_DESC*> (pArg);

	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	m_pStates = pDesc->pStates;

	return S_OK;
}

HRESULT FSM::CFSM::Bind_ShaderResources()
{
	return S_OK;
}

FSM::CFSM* FSM::CFSM::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	FSM::CFSM* pInstance = new FSM::CFSM(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Create : FSM::CFSM");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

FSM::CFSM* FSM::CFSM::Clone(void* pArg, CGameObject* pOwner)
{
	FSM::CFSM* pInstance = new FSM::CFSM(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : FSM::CFSM");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void FSM::CFSM::Free()
{
	__super::Free();

	class CState* m_pCurrentState = nullptr;
	map<size_t, class CState*>* m_pStates = { nullptr };

	SAFE_RELEASE(m_pCurrentState);

	map<size_t, class CState*>::iterator iter = m_pStates->begin();
	for (; iter != m_pStates->end(); ++iter) {
		SAFE_RELEASE(iter->second);
	}
}

void FSM::CFSM::Describe_Entity()
{
}
