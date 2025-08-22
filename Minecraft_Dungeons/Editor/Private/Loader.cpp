#include "pch.h"
#include "Loader.h"
#include "Terrain.h"
#include "DebugCamera.h"
#include "Fiona.h"
#include "DummyPlayer.h"
#include "GameInstance.h"
#include "MainApp.h"
#include "DummyCube.h"

CLoader::CLoader(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: m_pDevice{ pDevice }
	, m_pContext{ pContext }
	, m_pGameInstance{ CGameInstance::GetInstance() }
{
	SAFE_ADDREF(m_pGameInstance);
	SAFE_ADDREF(m_pDevice);
	SAFE_ADDREF(m_pContext);
}

unsigned int APIENTRY LoadingMain(void* pArg)
{
	CLoader* pLoader = static_cast<CLoader*>(pArg);

	if (FAILED(pLoader->Loading())) {
		assert(false);
		return 1;
	}

	return 0;
}

HRESULT CLoader::Initialize(LEVEL eNextLevelID)
{
	m_eNextLevelID = eNextLevelID;

	InitializeCriticalSection(&m_CriticalSection);

	m_hThread = (HANDLE)_beginthreadex(nullptr, 0, LoadingMain, this, 0, nullptr);
	if (0 == m_hThread)
		return E_FAIL;

	return S_OK;
}

HRESULT CLoader::Loading()
{

	if (FAILED(CoInitializeEx(nullptr, 0))) {
		return E_FAIL;
	}

	EnterCriticalSection(&m_CriticalSection);

	HRESULT		hr = {};

	switch (m_eNextLevelID)
	{
	case LEVEL::LOGO:
		hr = Loading_For_Logo();
		break;
	case LEVEL::MAP:
		hr = Loading_For_MapViewer();
		break;
	case LEVEL::OBJECT:
		hr = Loading_For_ObjectViewer();
		break;
	}

	LeaveCriticalSection(&m_CriticalSection);

	if (FAILED(hr))
		return E_FAIL;

	return S_OK;
}

void CLoader::Output()
{
	SetWindowText(g_hWnd, m_strMessage.c_str());
}

HRESULT CLoader::Loading_For_Logo()
{
	m_strMessage = TEXT("텍스쳐를(을) 로딩 중 입니다.");


	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PLANE,
		TEXT("../Bin/Resources/Textures/Terrain.png"), TEXT("Terrain"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PLANE,
		TEXT("../Bin/Resources/Textures/HUD/hotbarBackground0.dds"), TEXT("hotbarBackground"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PLANE,
		TEXT("../Bin/Resources/Textures/HUD/arrow_slot.dds"), TEXT("octagon_frame"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PLANE,
		TEXT("../Bin/Resources/Textures/HUD/heart_frame.dds"), TEXT("heart_frame"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PLANE,
		TEXT("../Bin/Resources/Textures/HUD/filled_heart.png"), TEXT("filled_heart"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PLANE,
		TEXT("../Bin/Resources/Textures/HUD/SkillSlot/SkillSlot%d.png"), TEXT("SkillSlot"), 4))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PLANE,
		TEXT("../Bin/Resources/Textures/HUD/Skill/SKill%d.png"), TEXT("Skill"), 32))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PLANE,
		TEXT("../Bin/Resources/Textures/HUD/SkillSlot/SkillSide%d.dds"), TEXT("SkillSide"), 2))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PLANE,
		TEXT("../Bin/Resources/Textures/Inventory/Inventory%d.png"), TEXT("Inventory"), 3))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PLANE,
		TEXT("../Bin/Resources/Textures/Misc/Scroll%d.png"), TEXT("Scroll"), 4))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PLANE,
		TEXT("../Bin/Resources/Textures/Item/Item%d.png"), TEXT("Item"), 95))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PLANE,
		TEXT("../Bin/Resources/Models/Fiona/fiona_D.png"), TEXT("fiona_D"), 1))) {
		return E_FAIL;
	}


	m_strMessage = TEXT("모델를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Fiona/Fiona.fbx", TEXT("Desc_Fiona")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Player/Player.fbx", TEXT("Desc_Player")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/AssassinArmor/AssassinArmor.fbx", TEXT("Desc_AssassinArmor")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Box/Box.fbx", TEXT("Desc_Box")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Coral_Blue/Coral_Blue.fbx", TEXT("Desc_Coral_Blue")))) {
		return E_FAIL;
	}

	m_strMessage = TEXT("셰이더를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Load_Effects(TEXT("../Bin/Resources/ShaderFiles/Shader_VtxNorTex.hlsl"),
		TEXT("FX_NORTEX"), VTXNORTEX::Elements, VTXNORTEX::iNumElements))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Effects(TEXT("../Bin/Resources/ShaderFiles/Shader_VtxMesh.hlsl"),
		TEXT("FX_MESH"), VTXMESH::Elements, VTXMESH::iNumElements))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Effects(TEXT("../Bin/Resources/ShaderFiles/Shader_VtxPosTex.hlsl"),
		TEXT("FX_POSTEX"), VTXPOSTEX::Elements, VTXPOSTEX::iNumElements))) {
		return E_FAIL;
	}

	m_strMessage = TEXT("객체원형를(을) 로딩 중 입니다.");
	/* For.Prototype_GameObject_Terrain */
	if (FAILED(m_pGameInstance->Add_Prototype<CTerrain>(ENUM_CLASS(LEVEL::STATIC), CTerrain::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CDebugCamera>(ENUM_CLASS(LEVEL::STATIC), CDebugCamera::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CFiona>(ENUM_CLASS(LEVEL::STATIC), CFiona::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CDummyPlayer>(ENUM_CLASS(LEVEL::STATIC), CDummyPlayer::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CDummyCube>(ENUM_CLASS(LEVEL::STATIC), CDummyCube::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("로딩이 완료되었습니다..");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_MapViewer()
{
	m_strMessage = TEXT("텍스쳐를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("모델를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("셰이더를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("객체원형를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("로딩이 완료되었습니다..");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_ObjectViewer()
{
	m_strMessage = TEXT("텍스쳐를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("모델를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("셰이더를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("객체원형를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("로딩이 완료되었습니다..");

	m_isFinished = true;

	return S_OK;
}

CLoader* CLoader::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eNextLevelID)
{
	CLoader* pInstance = new CLoader(pDevice, pContext);

	if (FAILED(pInstance->Initialize(eNextLevelID)))
	{
		MSG_BOX("Failed to Created : CLoader");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}


void CLoader::Free()
{
	__super::Free();

	WaitForSingleObject(m_hThread, INFINITE);

	CloseHandle(m_hThread);

	DeleteCriticalSection(&m_CriticalSection);

	SAFE_RELEASE(m_pGameInstance);
	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);
}
