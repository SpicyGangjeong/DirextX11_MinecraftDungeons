#include "pch.h"
#include "GameInstance.h"
#include "State.h"
#include "FSM.h"
#include "ContainerObject.h"

CState::CState(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: m_pDevice{ pDevice },
	m_pContext{ pContext },
	m_pGameInstance{ CGameInstance::GetInstance() }
{

}

void CState::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pOwner);
	SAFE_RELEASE(m_pTransform);
	SAFE_RELEASE(m_pFSM);
	SAFE_RELEASE(m_pModel);

	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);
	SAFE_RELEASE(m_pGameInstance);
}