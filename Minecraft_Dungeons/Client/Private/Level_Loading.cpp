#include "pch.h"
#include "Level_Loading.h"

#include "Loader.h"
#include "GameInstance.h"
#include "Layer.h"
#include "InfoInstance.h"
#include "Level_Logo.h"
#include "Level_Restart.h"
#include "Level_GamePlay.h"
#include "Level_Woods.h"
#include "Level_Final.h"
#include "LoadingCanvas.h"

CLevel_Loading::CLevel_Loading(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{

}

HRESULT CLevel_Loading::Initialize(LEVEL eNextLevelID)
{
	m_eNextLevelID = eNextLevelID;

	m_pLoader = CLoader::Create(m_pDevice, m_pContext, eNextLevelID);
	if (nullptr == m_pLoader) {
		return E_FAIL;
	}

	if (FAILED(Ready_Layer_BackGround(LAYER_UI))) {
		return E_FAIL;
	}
	return S_OK;
}

void CLevel_Loading::Update(_float fTimeDelta)
{
	if (true == m_pLoader->isFinished() /*&&
		m_pGameInstance->Key_Down(DIK_RETURN)*/)
	{
		pair<CLevel*, function<void()>> pairLevel = { nullptr, nullptr };
		SHADOW_LIGHT_DESC		ShadowDesc{};

		switch (m_eNextLevelID)
		{
		case LEVEL::LOGO:
			pairLevel = CLevel_Logo::Create(m_pDevice, m_pContext, m_eNextLevelID);
			break;
		case LEVEL::GAMEPLAY: 
		{
			ShadowDesc.vAt = _float4(-10.f, -10.f, 10.f, 1.f);
			ShadowDesc.fWidth = 300.f;
			ShadowDesc.fHeight = 300.f;
			CLIENT_LEVEL_DESC Desc = {};
			Desc.pChunks		= m_pLoader->Get_Chunks();
			Desc.pMarkers		= m_pLoader->Get_Markers();
			Desc.pTriggerBox	= m_pLoader->Get_TriggerBox();
			pairLevel = CLevel_GamePlay::Create(m_pDevice, m_pContext, m_eNextLevelID, &Desc);
		} break;
		case LEVEL::WOODS: 
		{
			ShadowDesc.vAt = _float4(120.f, 80.f, 280.f, 1.f);
			ShadowDesc.fWidth = 230.f;
			ShadowDesc.fHeight = 230.f;
			CLIENT_LEVEL_DESC Desc = {};
			Desc.pChunks		= m_pLoader->Get_Chunks();
			Desc.pMarkers		= m_pLoader->Get_Markers();
			Desc.pTriggerBox	= m_pLoader->Get_TriggerBox();
			pairLevel = CLevel_Woods::Create(m_pDevice, m_pContext, m_eNextLevelID, &Desc);
		}
			break;
		case LEVEL::FINAL: 
		{
			ShadowDesc.vAt = _float4(-40.f, -25.f, -50.f, 1.f);
			ShadowDesc.fWidth = 305.f;
			ShadowDesc.fHeight = 305.f;
			CLIENT_LEVEL_DESC Desc = {};
			Desc.pChunks		= m_pLoader->Get_Chunks();
			Desc.pMarkers		= m_pLoader->Get_Markers();
			Desc.pTriggerBox	= m_pLoader->Get_TriggerBox();
			pairLevel = CLevel_Final::Create(m_pDevice, m_pContext, m_eNextLevelID, &Desc);
		}
			break;
		case LEVEL::RESTART: 
		{
			pairLevel = CLevel_Restart::Create(m_pDevice, m_pContext, m_eNextLevelID);
		}
			break;
		default:
			break;
		}
		Capture_TerrainShadow(ShadowDesc);
		m_pGameInstance->Sound_StopAll();
		if (FAILED(m_pGameInstance->Change_Level(pairLevel.first))){
			return;
		}
		else {
			if (nullptr != pairLevel.second)
			{
				pairLevel.second();
			}
		}
	}

	if (false == m_bSoundPlayed) {
		m_bSoundPlayed = true;
		_uint iSound = SOUND::SD_KIND::UI_LEVELUP00;
		m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::BGM, false, false);
	}
}

void CLevel_Loading::Capture_TerrainShadow(Engine::SHADOW_LIGHT_DESC& ShadowDesc)
{
	{
		CLayer* pLayer = m_pGameInstance->Get_Layer(NEXT_LEVEL, LAYER_CHUNK);
		if (nullptr != pLayer) {
			ShadowDesc.fFar = 1000.f;
			ShadowDesc.fNear = 0.1f;
			_float3 vRollPichYaw = { 45.f, 45.f, 0.f };

			_matrix matRotation = XMMatrixRotationRollPitchYaw(XMConvertToRadians(vRollPichYaw.x), XMConvertToRadians(vRollPichYaw.y), XMConvertToRadians(vRollPichYaw.z));
			XMStoreFloat4(&ShadowDesc.vEye, XMLoadFloat4(&ShadowDesc.vAt) - matRotation.r[2] * (ShadowDesc.fFar * 0.25f));

			if (FAILED(m_pGameInstance->Ready_Shadow_Light(ShadowDesc))) {
				assert(false);
			}

			const list<CGameObject*>* pObjects = pLayer->Get_Objects();
			_float4 vPos = {};
			for (auto& pObject : *pObjects) {
				if (FAILED(m_pGameInstance->Add_RenderGroup(RENDER::PRESHADOW, pObject, vPos, FLT_MAX))) {
					assert(false);
				}
			}
			m_pGameInstance->Render_PreShadow();
		}
	}
}

HRESULT CLevel_Loading::Render()
{
	m_pLoader->Output();

	return S_OK;
}

HRESULT CLevel_Loading::Ready_Layer_BackGround(const _wstring& strLayerTag)
{
	CUIObject::UIOBJECT_DESC UIDesc = {};
	UIDesc.fSizeX = (_float)g_iWinSizeX;
	UIDesc.fSizeY = (_float)g_iWinSizeY;
	UIDesc.fX = _float(g_iWinSizeX >> 1);
	UIDesc.fY = _float(g_iWinSizeY >> 1);
	UIDesc.fSpeedPerSec = 5.f;
	UIDesc.fRotationPerSec = XMConvertToRadians(60.f);
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CLoadingCanvas>(g_iStaticLevel, ENUM_CLASS(LEVEL::LOADING), strLayerTag, &UIDesc))) {
		return E_FAIL;
	}
	return S_OK;
}

CLevel_Loading* CLevel_Loading::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID, LEVEL eNextLevelID)
{
	CLevel_Loading* pInstance = new CLevel_Loading(pDevice, pContext, eLevelID);

	if (FAILED(pInstance->Initialize(eNextLevelID)))
	{
		MSG_BOX("Failed to Created : CLevel_Loading");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}



void CLevel_Loading::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pLoader);


}

HRESULT CLevel_Loading::Initialize()
{
	assert(false && TEXT("Denied"));
	return E_NOTIMPL;
}
