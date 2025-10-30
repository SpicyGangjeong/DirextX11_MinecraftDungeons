#include "pch.h"
#include "Level_SkillStudio.h"
#include "GameInstance.h"
#include "InfoInstance.h"
#include "DebugCamera.h"
#include "EffectGroup_ShadowTrap.h"
#include "EffectGroup_GlowingBrand.h"
#include "EffectGroup_Nightmare.h"
#include "EffectGroup_DanceofFury.h"
#include "EffectGroup_RageSpear.h"
#include "EffectGroup_SilentSmasher.h"
#include "EffectGroup_Eclipse_Cadenza.h"
#include "EffectGroup_ShadowDot.h"
#include "EffectGroup_Explosion.h"
#include "EffectGroup_Valtan_Spin.h"
#include "EffectGroup_Portal.h"
#include "EffectGroup_ReviveZone.h"
#include "EffectGroup_Valtan_StrikeField.h"
#include "EffectGroup_Valtan_AttSpin.h"
#include "EffectGroup_Valtan_HammerFall.h"
#include "EffectGroup_Valtan_BackBoneGas.h"
#include "EffectGroup_Flamed.h"
#include "EffectGroup_MobSpawner_Spark.h"
#include "EffectGroup_Healed.h"
#include "EffectGroup_Player_Attacked.h"
#include "EffectGroup_Skeleton_Attacked.h"
#include "EffectGroup_Zombie_Attacked.h"
#include "EffectGroup_Valtan_FirePillar.h"
#include "EffectGroup_FireBlock.h"
#include "EffectGroup_Razer.h"
#include "DummyCube.h"



CLevel_SkillStudio::CLevel_SkillStudio(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{

}

HRESULT CLevel_SkillStudio::Initialize()
{
	Ready_Lights();
	if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera")))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Layer_BackGround(TEXT("Layer_BackGround")))) {
		return E_FAIL;
	}
	return S_OK;
}

void CLevel_SkillStudio::Update(_float fTimeDelta)
{
	if (nullptr != m_pEffect) {
		if (true == m_pEffect->isDead()) {
			SAFE_RELEASE(m_pEffect);
		}
	}
	GUI::DragFloat("fAnimDuration", &m_fAnimDuration, 0.1f, 0.f, 7.f);
	GUI::DragFloat("fMaxDuration", &m_fMaximumLifeTime, 0.1f, 0.f, 7.f);
	Render_LoadOption();
}

HRESULT CLevel_SkillStudio::Render()
{
	SetWindowText(g_hWnd, TEXT("이펙트에디터레벨입니다"));

	return S_OK;
}


void CLevel_SkillStudio::Ready_Lights()
{
	LIGHT_DESC			LightDesc{};

	LightDesc.eType = LIGHT::DIRECTIONAL;
	LightDesc.vDiffuse = _float4(0.5f, 0.5f, 0.5f, 1.f);
	LightDesc.vAmbient = _float4(0.2f, 0.2f, 0.2f, 1.f);
	LightDesc.vSpecular = _float4(1.f, 1.f, 1.f, 1.f);
	LightDesc.vDirection = _float4(1.f, -1.f, 1.f, 0.f);

	if (FAILED(m_pGameInstance->On_Light(NEXT_LEVEL, TEXT("Main_Light"), LightDesc, nullptr))) {
		return ;
	}
}
HRESULT CLevel_SkillStudio::Ready_Layer_BackGround(const _wstring& strLayerTag)
{
	CGameObject* pObject = { nullptr };
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDummyCube>(g_iStaticLevel, ENUM_CLASS(LEVEL::OBJECT), strLayerTag, nullptr, nullptr, &pObject))) {
		return E_FAIL;
	}
	pObject->Find_Component<CTransform>("Main_CTransform")->Set_State(STATE::POSITION, XMVectorSet(-10.f, 0.f, -10.f, 1.f));
	return S_OK;
}

HRESULT CLevel_SkillStudio::Ready_Layer_Camera(const _wstring& strLayerTag)
{
	CDebugCamera::CAMERA_DEBUG_DESC			CameraDesc{};
	CameraDesc.fFovy = XMConvertToRadians(60.0f);
	CameraDesc.fNear = 0.1f;
	CameraDesc.fFar = 500.f;
	CameraDesc.vEye = _float3(0.f, 10.f, -10.f);
	CameraDesc.vAt = _float3(0.f, 0.f, 0.f);
	CameraDesc.fSpeedPerSec = 5.f;
	CameraDesc.fRotationPerSec = XMConvertToRadians(90.f);
	CameraDesc.fMouseSensor = 0.05f;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDebugCamera>(g_iStaticLevel, ENUM_CLASS(LEVEL::OBJECT), strLayerTag, &CameraDesc))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_SkillStudio::Create_Effect()
{
	SAFE_RELEASE(m_pEffect);

	CEffectGroup::EFFECTGROUP_DESC Desc = {};
	Desc.vScale = { 1.f, 1.f, 1.f };
	Desc.vEulerRadian = { 0.f, 0.f, 0.f };
	Desc.vTranslation = { -10.f, 0.01f, -10.f };
	Desc.fMaximumLifeTime = m_fMaximumLifeTime;
	Desc.fAnimDuration = m_fAnimDuration;
	Desc.fPlaySpeed = 2.f;
	switch (m_iSelectedSkill) {
	case 0:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_ShadowTrap>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 1:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_GlowingBrand>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 2:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Nightmare>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 3:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_DanceofFury>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 4:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_RageSpear>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 5:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_SilentSmasher>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 6:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Eclipse_Cadenza>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 7:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_ShadowDot>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 8:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Explosion>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 9:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Valtan_Spin>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 10:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Valtan_StrikeField>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 11:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Portal>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 12:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_ReviveZone>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 13:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Valtan_HammerFall>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 14:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Razer>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 15:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Flamed>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 16:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Healed>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 17:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_MobSpawner_Spark>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 18:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Zombie_Attacked>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 19:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Skeleton_Attacked>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 20:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Player_Attacked>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 21:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Valtan_BackBoneGas>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 22:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Valtan_AttSpin>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 23:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_FireBlock>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, nullptr, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	case 24:
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Valtan_FirePillar>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
			return E_FAIL;
		} break;
	default:
		break;
	}
	SAFE_ADDREF(m_pEffect);
	return S_OK;
}

void CLevel_SkillStudio::Render_LoadOption()
{
	GUI::Begin("EffectOption");
	if (nullptr != m_pEffect) {

	}
	else {
		if (false == m_bReadyToCreate) {

		}
		else {
			GUI::ListBox("Skills", &m_iSelectedSkill, m_szSkillNames, EFFECT_GROUP_VARIATION);
			if (GUI::Button("Create_NewEffect")) {
				Create_Effect();
			}
		}
	}
	GUI::End();
}
CLevel_SkillStudio* CLevel_SkillStudio::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
{
	CLevel_SkillStudio* pInstance = new CLevel_SkillStudio(pDevice, pContext, eLevelID);

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created : CLevel_SkillStudio");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CLevel_SkillStudio::Free()
{
	__super::Free();
	SAFE_RELEASE(m_pEffect);

}
