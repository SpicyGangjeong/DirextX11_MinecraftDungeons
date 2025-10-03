#include "pch.h"
#include "Level_Restart.h"
#include "GameInstance.h"
#include "Level_Loading.h"
#include "InfoInstance.h"



CLevel_Restart::CLevel_Restart(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{

}

HRESULT CLevel_Restart::Initialize(void* pArg)
{
	CLIENT_LEVEL_DESC* pDesc = static_cast<CLIENT_LEVEL_DESC*>(pArg);

	if (FAILED(Ready_Layer_UI(LAYER_UI))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_Restart::Initialize()
{
	assert(false);
	return E_FAIL;
}

void CLevel_Restart::Update(_float fTimeDelta)
{
	if (true == m_pGameInstance->Check_LevelShouldChange()) {
		if (FAILED(m_pGameInstance->Change_Level(CLevel_Loading::Create(m_pDevice, m_pContext, LEVEL::LOADING, LEVEL::FINAL)))) {
			return;
		}
	}
}

HRESULT CLevel_Restart::Render()
{
	return S_OK;
}

HRESULT CLevel_Restart::Ready_Layer_UI(const _wstring& strLayerTag)
{
	return S_OK;
}

CLevel_Restart* CLevel_Restart::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID, void* pArg)
{
	CLevel_Restart* pInstance = new CLevel_Restart(pDevice, pContext, eLevelID);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Created : CLevel_Restart");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CLevel_Restart::Free()
{
	__super::Free();

}
