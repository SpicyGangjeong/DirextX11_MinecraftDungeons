#include "pch.h"
#include "MainApp.h"
#include "DebugCamera.h"
#include "GameInstance.h"
#include "InfoInstance.h"
#include "Level_Loading.h"
#include "LoadingPannel.h"
#include "LoadingCanvas.h"


#ifdef _DEBUG
_float g_fTimeMult = 1.f;
#endif // _DEBUG

CInfoInstance* CMainApp::s_pInfoInstance = { nullptr };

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
	EngineDesc.iStaticLevel = g_iStaticLevel;
	EngineDesc.iBackUpLevel = ENUM_CLASS(LEVEL::BACKUP);
	EngineDesc.iNumLevels = ENUM_CLASS(LEVEL::END);
	EngineDesc.iNumCollidableGroup = ENUM_CLASS(COLLIDABLEOBJECT::END);

	if (FAILED(m_pGameInstance->Initialize_Engine(EngineDesc, &m_pDevice, &m_pContext))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Default_Setting())){
		return E_FAIL;
	}

	if (FAILED(Ready_Prototypes())) {
		return E_FAIL;
	}

	if (FAILED(Start_Level(LEVEL::LOGO))) {
		return E_FAIL;
	}

	if (FAILED(Ready_IMGUI())) {
		return E_FAIL;
	}

	return S_OK;
}

void CMainApp::Update(_float fTimeDelta)
{
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	GUI::NewFrame();
#ifdef _DEBUG
	m_pGameInstance->Present_TimeCost();
	GUI::DragFloat("fTimeMult", &g_fTimeMult, 0.01f, 0.f, 4.f);
	m_pGameInstance->Update_Engine(fTimeDelta * g_fTimeMult);
#endif // _DEBUG
#ifndef _DEBUG
	m_pGameInstance->Update_Engine(fTimeDelta);
#endif // !_DEBUG
}

HRESULT CMainApp::Render()
{
	_float4			vClearColor = _float4(0.f, 0.f, 1.f, 1.f);

	m_pGameInstance->Render_Begin(&vClearColor);

	m_pGameInstance->Draw();
	GUI::Render();
	m_pGameInstance->Render_Font(TEXT("HYHL"), TEXT("피곤해 못 써"), _float2(0.f, 0.f), XMVectorSet(1.f, 0.f, 0.f, 1.f));
	ImGui_ImplDX11_RenderDrawData(GUI::GetDrawData());
	m_pGameInstance->Render_End();

	return S_OK;
}

void CMainApp::Compute_FrameCount()
{
	m_pGameInstance->Compute_FrameCount();
}

HRESULT CMainApp::Initialize_Information(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	if (nullptr != s_pInfoInstance) {
		return E_FAIL;
	}
	s_pInfoInstance = CInfoInstance::GetInstance();
	if (nullptr == s_pInfoInstance) {
		return E_FAIL;
	}
	SAFE_ADDREF(s_pInfoInstance);
	if (FAILED(s_pInfoInstance->Initialize_Informations(pDevice, pContext))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CMainApp::Ready_Default_Setting()
{
	if (FAILED(m_pGameInstance->Load_Font(TEXT("../Bin/Resources/Fonts/HYHL.spritefont"), TEXT("HYHL")))){
		return E_FAIL;
	}

	LIGHT_DESC			LightDesc{};

	LightDesc.eType = LIGHT::DIRECTIONAL;
	LightDesc.vDiffuse = _float4(0.5f, 0.5f, 0.5f, 1.f);
	LightDesc.vAmbient = _float4(0.2f, 0.2f, 0.2f, 1.f);
	LightDesc.vSpecular = _float4(1.f, 1.f, 1.f, 1.f);
	LightDesc.vDirection = _float4(1.f, -1.f, 1.f, 0.f);

	if (FAILED(m_pGameInstance->Add_Light(LightDesc))) {
		return E_FAIL;
	}


	SHADOW_LIGHT_DESC		ShadowDesc{};
	ShadowDesc.vEye = _float4(50.f, 50.f, -50.f, 1.f);
	ShadowDesc.vAt = _float4(-10.f, -10.f, 10.f, 1.f);
	ShadowDesc.fFovy = XMConvertToRadians(120.0f);
	ShadowDesc.fAspect = static_cast<_float>(g_iWinSizeX) / g_iWinSizeY;
	ShadowDesc.fNear = 0.1f;
	ShadowDesc.fFar = 300.f;

	if (FAILED(m_pGameInstance->Ready_Shadow_Light(ShadowDesc))){
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CMainApp::Start_Level(LEVEL eLevelID)
{
	if (FAILED(m_pGameInstance->Change_Level(CLevel_Loading::Create(m_pDevice, m_pContext, LEVEL::LOADING, eLevelID)))){
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CMainApp::Ready_Prototypes()
{
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/Loading/LoadingScreen%d.dds"), TEXT("LoadingScreen"), 40))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/Loading/Misc/Loader/loader%d.dds"), TEXT("loader"), 59))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CLoadingPannel>(g_iStaticLevel, CLoadingPannel::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CLoadingCanvas>(g_iStaticLevel, CLoadingCanvas::Create(m_pDevice, m_pContext)))) {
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
		font = io.Fonts->AddFontFromFileTTF(strFontTag.c_str(), 10.f, NULL, io.Fonts->GetGlyphRangesKorean());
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

	s_pInfoInstance->Release_Informations();
	SAFE_RELEASE(s_pInfoInstance);

	Release_IMGUI();

	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);

	m_pGameInstance->Release_Engine();

	SAFE_RELEASE(m_pGameInstance);
}
