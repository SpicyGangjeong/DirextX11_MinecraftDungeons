#include "pch.h"
#include "MainApp.h"

#include "GameInstance.h"

#include "Level_Loading.h"
#include "LoadingPannel.h"
#include "LoadingCanvas.h"
#include "HotBarPannel.h"
#include "HpBarPannel.h"
#include "ArrowSlotPannel.h"
#include "GamePlayCanvas.h"
#include "HPProgressBar.h"

CMainApp::CMainApp()
	: m_pGameInstance{ CGameInstance::GetInstance() }
{


	SAFE_ADDREF(m_pGameInstance);
}

HRESULT CMainApp::Initialize()
{
	ENGINE_DESC				EngineDesc{};
	EngineDesc.hInstance = g_hInstance;
	EngineDesc.hWnd = g_hWnd;
	EngineDesc.eWindowMode = WINMODE::WIN;
	EngineDesc.iWinSizeX = g_iWinSizeX;
	EngineDesc.iWinSizeY = g_iWinSizeY;
	EngineDesc.iStaticLevel = ENUM_CLASS(LEVEL::STATIC);
	EngineDesc.iBackUpLevel = ENUM_CLASS(LEVEL::BACKUP);
	EngineDesc.iNumLevels = ENUM_CLASS(LEVEL::END);

	if (FAILED(m_pGameInstance->Initialize_Engine(EngineDesc, &m_pDevice, &m_pContext)))
		return E_FAIL;

	if (FAILED(Ready_Default_Setting()))
		return E_FAIL;

	if (FAILED(Ready_Prototypes()))
		return E_FAIL;

	if (FAILED(Start_Level(LEVEL::LOGO)))
		return E_FAIL;

	if (FAILED(Ready_IMGUI()))
		return E_FAIL;

	return S_OK;
}

void CMainApp::Update(_float fTimeDelta)
{
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	GUI::NewFrame();
#ifdef _DEBUG
	m_pGameInstance->Present_TimeCost();
#endif // _DEBUG
	m_pGameInstance->Update_Engine(fTimeDelta);
}

HRESULT CMainApp::Render()
{
	_float4			vClearColor = _float4(0.f, 0.f, 1.f, 1.f);

	m_pGameInstance->Render_Begin(&vClearColor);

	m_pGameInstance->Draw();
	GUI::Render();
	ImGui_ImplDX11_RenderDrawData(GUI::GetDrawData());
	m_pGameInstance->Render_End();

	return S_OK;
}

void CMainApp::Compute_FrameCount()
{
	m_pGameInstance->Compute_FrameCount();
}

HRESULT CMainApp::Ready_Default_Setting()
{

	return S_OK;
}

HRESULT CMainApp::Start_Level(LEVEL eLevelID)
{
	if (FAILED(m_pGameInstance->Change_Level(CLevel_Loading::Create(m_pDevice, m_pContext, LEVEL::LOADING, eLevelID))))
		return E_FAIL;

	return S_OK;
}

HRESULT CMainApp::Ready_Prototypes()
{
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PLANE,
		TEXT("../Bin/Resources/Textures/Default%d.png"), TEXT("BackGrounds"), 2))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PLANE,
		TEXT("../Bin/Resources/Textures/Loading/LoadingScreen%d.png"), TEXT("LoadingScreen"), 40))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PLANE,
		TEXT("../Bin/Resources/Textures/Loading/Misc/Loader/loader%d.png"), TEXT("loader"), 59))) {
		return E_FAIL;
	}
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
		TEXT("../Bin/Resources/Models/Fiona/fiona_D.png"), TEXT("fiona_D"), 1))) {
		return E_FAIL;
	}

	if (FAILED(m_pGameInstance->Load_Effects(TEXT("../Bin/Resources/ShaderFiles/Shader_VtxPosTex.hlsl"),
		TEXT("FX_POSTEX"), VTXPOSTEX::Elements, VTXPOSTEX::iNumElements))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Effects(TEXT("../Bin/Resources/ShaderFiles/Shader_VtxNorTex.hlsl"),
		TEXT("FX_NORTEX"), VTXNORTEX::Elements, VTXNORTEX::iNumElements))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Effects(TEXT("../Bin/Resources/ShaderFiles/Shader_VtxMesh.hlsl"),
		TEXT("FX_MESH"), VTXMESH::Elements, VTXMESH::iNumElements))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Meshes("../Bin/Resources/Models/Fiona/Fiona.fbx", TEXT("Meshes_Fiona")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CLoadingPannel>(ENUM_CLASS(LEVEL::STATIC), CLoadingPannel::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CLoadingCanvas>(ENUM_CLASS(LEVEL::STATIC), CLoadingCanvas::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CHotBarPannel>(ENUM_CLASS(LEVEL::STATIC), CHotBarPannel::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CHpBarPannel>(ENUM_CLASS(LEVEL::STATIC), CHpBarPannel::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CHPProgressBar>(ENUM_CLASS(LEVEL::STATIC), CHPProgressBar::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CArrowSlotPannel>(ENUM_CLASS(LEVEL::STATIC), CArrowSlotPannel::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CGamePlayCanvas>(ENUM_CLASS(LEVEL::STATIC), CGamePlayCanvas::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CMainApp::Ready_IMGUI()
{
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO(); (void)io;
	ImFont* font = nullptr;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
	io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

	ImGui::StyleColorsDark();

	ImGui_ImplWin32_Init(g_hWnd);
	ImGui_ImplDX11_Init(m_pDevice, m_pContext);

	string strFontTag = "../Bin/Resources/Fonts/SHOWG.TTF";

	ifstream ifile;

	ifile.open(strFontTag);
	if (ifile)
	{
		font = io.Fonts->AddFontFromFileTTF(strFontTag.c_str(), 16.f, NULL, io.Fonts->GetGlyphRangesKorean());
	}
	IM_ASSERT(font != NULL);
	return S_OK;
}

HRESULT CMainApp::Release_IMGUI()
{
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
	return S_OK;
}

CMainApp* CMainApp::Create()
{
	CMainApp* pInstance = new CMainApp();

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created : CMainApp");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CMainApp::Free()
{
	__super::Free();

	Release_IMGUI();

	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);

	m_pGameInstance->Release_Engine();

	SAFE_RELEASE(m_pGameInstance);
}
