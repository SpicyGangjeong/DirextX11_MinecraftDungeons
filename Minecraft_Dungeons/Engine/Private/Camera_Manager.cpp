#include "pch.h"
#include "Camera_Manager.h"
#include "GameInstance.h"

CCamera_Manager::CCamera_Manager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    :CBase(),
    m_pDevice{ pDevice },
    m_pContext{ pContext },
    m_pGameInstance{ CGameInstance::GetInstance() }
{
    SAFE_ADDREF(m_pDevice);
    SAFE_ADDREF(m_pContext);
    SAFE_ADDREF(m_pGameInstance);
}

HRESULT CCamera_Manager::Update(_float fTimeDelta)
{
	return S_OK;
}
HRESULT CCamera_Manager::Initialize()
{
	return S_OK;
}
CCamera_Manager* CCamera_Manager::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext) 
{
    CCamera_Manager* pInstance = new CCamera_Manager(pDevice, pContext);
    if (FAILED(pInstance->Initialize())) {
        SAFE_RELEASE(pInstance);
    }
    return pInstance;
}
void CCamera_Manager::Free()
{
	__super::Free();

    SAFE_RELEASE(m_pDevice);
    SAFE_RELEASE(m_pContext);
    SAFE_RELEASE(m_pGameInstance);
}
