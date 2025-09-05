#include "pch.h"

#include "GameInstance.h"
#include "State.h"

FSM::CState::CState(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: m_pDevice{ pDevice },
	m_pContext{ pContext }
	, m_pGameInstance{ CGameInstance::GetInstance() }
{

}

HRESULT FSM::CState::Initialize(void* pArg)
{
	return S_OK;
}

void FSM::CState::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);
	SAFE_RELEASE(m_pGameInstance);
}