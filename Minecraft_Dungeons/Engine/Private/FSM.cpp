#include "pch.h"

#include "FSM.h"
#include "State.h"


void FSM::CFSM::ChangeState(CState* pNewState)
{
	if (nullptr != m_pCurrentState){
		SAFE_RELEASE(m_pPrevState);
		m_pPrevState = m_pCurrentState;

		m_pCurrentState->Exit();
	} 
	m_pCurrentState = pNewState;
	m_pCurrentState->Enter();
}
void FSM::CFSM::Update(_float fDeltaTime)
{
	if (m_pCurrentState)
	{
		m_pCurrentState->Update();
	}
}