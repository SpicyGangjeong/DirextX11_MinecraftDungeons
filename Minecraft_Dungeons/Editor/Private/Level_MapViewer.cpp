#include "pch.h"
#include "Level_MapViewer.h"
#include "GameInstance.h"
#include "Terrain.h"
#include "DebugCamera.h"
#include "Material.h"
#include "Model.h"
#include "Mesh.h"
#include "DummyObject.h"
#include "DummyCube.h"


CLevel_MapViewer::CLevel_MapViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{

}

HRESULT CLevel_MapViewer::Initialize()
{
	if (FAILED(Ready_Lights())) {
		return E_FAIL;
	}

	if (FAILED(Ready_Layer_Camera(TEXT("Layer_Camera")))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Layer_BackGround(TEXT("Layer_BackGround")))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Layer_Cubes(TEXT("Layer_Cubes")))) {
		return E_FAIL;
	}
	return S_OK;
}

void CLevel_MapViewer::Update(_float fTimeDelta)
{
	if (m_bWelcome) {
		Render_Welcome();
		return;
	}
	Render_MapOption();
}

HRESULT CLevel_MapViewer::Render()
{
	SetWindowText(g_hWnd, TEXT("에디터레벨입니다"));
	return S_OK;
}

HRESULT CLevel_MapViewer::Ready_Lights()
{


	return S_OK;
}

HRESULT CLevel_MapViewer::Ready_Layer_BackGround(const _wstring& strLayerTag)
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CTerrain>(ENUM_CLASS(LEVEL::STATIC), ENUM_CLASS(LEVEL::OBJECT), strLayerTag))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CLevel_MapViewer::Ready_Layer_Camera(const _wstring& strLayerTag)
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

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDebugCamera>(ENUM_CLASS(LEVEL::STATIC), ENUM_CLASS(LEVEL::OBJECT), strLayerTag, &CameraDesc))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_MapViewer::Ready_Layer_Cubes(const _wstring& strLayerTag)
{
	return S_OK;
}

HRESULT CLevel_MapViewer::Render_Welcome()
{
	GUI::Begin("Map_Option");
	GUI::InputText("Path", m_szPath, ((int)(sizeof(m_szPath) / sizeof(*(m_szPath)))));
	if (GUI::Button("Load Map Binary")) {
		m_bWelcome = false;
		Load_Map(m_szPath);
	}
	GUI::End();
	return S_OK;
}

HRESULT CLevel_MapViewer::Render_MapOption()
{
	return S_OK;
}
HRESULT CLevel_MapViewer::Load_Map(const _char* pMapFilePath)
{
	_wstring wstrPath = CMyTools::ToWstring(pMapFilePath);
	HANDLE	hFile = CreateFile(wstrPath.c_str(), GENERIC_READ, NULL, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE) {
		return E_FAIL;
	}
	_uint iSize[3] = { 38, 13, 42 };
	DWORD dwByte = {};
	DWORD dwNumElements = iSize[0] * iSize[1] * iSize[2];
	DWORD dwSizeElements = (DWORD)(sizeof(_byte));
	DWORD dwReadSize = (DWORD)(dwNumElements * 1.5f);
	vector<_byte> vTempContainer = {};
	vTempContainer.resize(dwReadSize + 1);
	vector<DECOMPRESSED_BLOCKINFO> vInfo= {};
	vInfo.reserve(dwNumElements);
	DWORD dwRealFileSize = GetFileSize(hFile, nullptr);
	if (!ReadFile(hFile, vTempContainer.data(), dwReadSize, &dwByte, nullptr)) {
		DWORD dwErr = GetLastError();
		CloseHandle(hFile);
		return E_FAIL;
	}
	CloseHandle(hFile);

	DWORD dwBitPos = { 0 };
	for (DWORD i = 0; i < dwNumElements; ++i) {
		DECOMPRESSED_BLOCKINFO tagInfo{};
		
		DWORD bytePos = dwBitPos / 8; // 시작위치
		DWORD bitOffset = dwBitPos % 8;

		DWORD raw = vTempContainer[bytePos] | (vTempContainer[bytePos + 1] << 8) | (vTempContainer[bytePos + 2] << 16);

		// 원하는 위치로 시프트
		raw >>= bitOffset;

		// 12비트 값 추출
		BYTE blockInfo = (BYTE)(raw & 0xFF);       // 하위 8비트
		BYTE blockMask = (BYTE)((raw >> 8) & 0x0F); // 상위 4비트

		tagInfo.cBlockID = blockInfo;
		tagInfo.cBlockMask = blockMask;

		dwBitPos += 12;
		vInfo.push_back(tagInfo);
	}


	for (_uint iIndexY = 0; iIndexY < iSize[1]; ++iIndexY) {
		for (_uint iIndexZ = 0; iIndexZ < iSize[2]; ++iIndexZ) {
			for (_uint iIndexX = 0; iIndexX < iSize[0]; ++iIndexX) {
				_uint index = iIndexY * (iSize[0] * iSize[2]) + iIndexZ * iSize[0] + iIndexX;
				_char szResult[100] = {};
				sprintf_s(szResult, "%d\n", index);
				OutputDebugStringA(szResult);
				if (0 < vTempContainer[index]) {
					CDummyCube* pObject = nullptr;
					if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDummyCube>(ENUM_CLASS(LEVEL::STATIC), CURRENT_LEVEL,
						LAYER_CUBE, nullptr, nullptr, reinterpret_cast<CGameObject**>(&pObject)))) {
						return E_FAIL;
					}
					CTransform* pTransform = pObject->Get_Component<CTransform>();
					pTransform->Set_State(STATE::POSITION, XMVectorSet((_float)iIndexX *2.f, (_float)iIndexY*2.f, -(_float)iIndexZ * 2.f, 1.f));
				}
			}
		}
	}
	return S_OK;
}


HRESULT CLevel_MapViewer::Save_Map(const _char* pMapFilePath)
{
	return S_OK;
}

size_t CLevel_MapViewer::Get_FastIndex(int x, int y, int z, int X, int Y, int Z)
{
	return (size_t)y * (size_t)(X * Z) + (size_t)z * (size_t)X + (size_t)x;
}

CLevel_MapViewer* CLevel_MapViewer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
{
	CLevel_MapViewer* pInstance = new CLevel_MapViewer(pDevice, pContext, eLevelID);

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created : CLevel_MapViewer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CLevel_MapViewer::Free()
{
	__super::Free();


}
