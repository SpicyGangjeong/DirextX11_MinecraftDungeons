#include "pch.h"
#include "Level_MapViewer.h"
#include "GameInstance.h"
#include "Terrain.h"
#include "DebugCamera.h"
#include "DummyPlayer.h"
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
	if (FAILED(Ready_Layer_Player(TEXT("Layer_Player")))) {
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
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CTerrain>(ENUM_CLASS(LEVEL::STATIC), NEXT_LEVEL, strLayerTag, nullptr, nullptr, reinterpret_cast<CGameObject**>(&m_pTerrain)))) {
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

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDebugCamera>(ENUM_CLASS(LEVEL::STATIC), NEXT_LEVEL, strLayerTag, &CameraDesc))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_MapViewer::Ready_Layer_Cubes(const _wstring& strLayerTag)
{
	return S_OK;
}
HRESULT CLevel_MapViewer::Ready_Layer_Player(const _wstring& strLayerTag)
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDummyPlayer>(ENUM_CLASS(LEVEL::STATIC), NEXT_LEVEL, strLayerTag, nullptr, nullptr, &m_pObject))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT CLevel_MapViewer::Render_Welcome()
{
	GUI::Begin("Map_Option");
	if (GUI::Button("Load Map Binary")) {
		m_bWelcome = false;
		Load_Map(m_strPath);
	}
	GUI::End();
	return S_OK;
}

HRESULT CLevel_MapViewer::Render_MapOption()
{
	static _uint s_iIndexY = { 0 };
	static _bool s_bShowMask = { false };
	if (GUI::Button("Y_Up")) {
		s_iIndexY++;
		if (s_iIndexY == m_iSize[1]) {
			s_iIndexY = 0;
		}
	}
	GUI::SameLine();
	if (GUI::Button("Y_Down")) {
		if (s_iIndexY != 0) {
			s_iIndexY--;
		}
	}
	GUI::SameLine();
	if (GUI::Button("Toggle_Mask")) {
		s_bShowMask = !s_bShowMask;
	}
	if (GUI::BeginTable("BlockMasks", m_iSize[2]))
	{
		//for (_uint iIndexZ = 0; iIndexZ < m_iSize[2]; iIndexZ++)
		//{
		//	GUI::TableNextRow();
		//	for (_uint  iIndexX = 0; iIndexX < m_iSize[0]; iIndexX++)
		//	{
		//		GUI::TableSetColumnIndex(iIndexX);
		//		if (s_bShowMask) {
		//			_byte byteMask = m_pBlockMasks[s_iIndexY * (m_iSize[0] * m_iSize[2]) + iIndexZ * m_iSize[0] + iIndexX];
		//			GUI::Text("%d%d%d%d",
		//				((byteMask & 0b1000) ? 1 : 0),
		//				((byteMask & 0b0100) ? 1 : 0),
		//				((byteMask & 0b0010) ? 1 : 0),
		//				((byteMask & 0b0001) ? 1 : 0));
		//		}
		//		else {
		//			_ubyte iBlockID = m_vInfo[s_iIndexY * (m_iSize[0] * m_iSize[2]) + iIndexZ * m_iSize[0] + iIndexX].BlockID;

		//			GUI::Text("%u", iBlockID);
		//		}
		//	}
		//}
		GUI::EndTable();
		for (pair<_uint, _uint> PairBlock : m_BlocksSet) {
			GUI::Text("%u, %u", PairBlock.first, PairBlock.second);
		}
	}
	return S_OK;
}
HRESULT CLevel_MapViewer::Load_Map(const _char* pMapFilePath)
{
	_wstring wstrPath = CMyTools::ToWstring(pMapFilePath);
	HANDLE	hFile = CreateFile(wstrPath.c_str(), GENERIC_READ, NULL, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, NULL);
	if (hFile == INVALID_HANDLE_VALUE) {
		return E_FAIL;
	}
	DWORD dwByte = {};
	DWORD dwNumElements = m_iSize[0] * m_iSize[1] * m_iSize[2];
	m_pBlockMasks = new _ubyte[dwNumElements];
	DWORD dwReadSize = (DWORD)(dwNumElements * 1.5f);

	vector<_ubyte> vTempContainer = {};
	vTempContainer.resize(dwReadSize);
	m_vInfo.resize(dwNumElements);

	if (!ReadFile(hFile, vTempContainer.data(), dwReadSize, &dwByte, nullptr)) {
		DWORD dwErr = GetLastError();
		CloseHandle(hFile);
		return E_FAIL;
	}
	CloseHandle(hFile);

	for (_uint iIndexY = 0; iIndexY < m_iSize[1]; ++iIndexY) {
		for (_uint iIndexZ = 0; iIndexZ < m_iSize[2]; ++iIndexZ) {
			for (_uint iIndexX = 0; iIndexX < m_iSize[0]; ++iIndexX) {
				_uint index = iIndexY * (m_iSize[0] * m_iSize[2]) + iIndexZ * m_iSize[0] + iIndexX;
				_char szResult[100] = {};
				sprintf_s(szResult, "%d\n", index);
				OutputDebugStringA(szResult);

				m_vInfo[index].BlockID = vTempContainer[index];
				if (m_BlocksSet.find(vTempContainer[index]) == m_BlocksSet.end()) {
					m_BlocksSet.emplace(vTempContainer[index], 1);
				}
				else {
					m_BlocksSet[vTempContainer[index]]++;
				}

				if (0 < vTempContainer[index]) {
					CDummyCube* pObject = nullptr;
					if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDummyCube>(ENUM_CLASS(LEVEL::STATIC), CURRENT_LEVEL,
						LAYER_CUBE, nullptr, nullptr, reinterpret_cast<CGameObject**>(&pObject)))) {
						return E_FAIL;
					}

					CTransform* pTransform = pObject->Get_Component<CTransform>();
					pTransform->Set_State(STATE::POSITION, XMVectorSet((_float)iIndexX *2.f, (_float)iIndexY*2.f, -(_float)iIndexZ * 2.f, 1.f));
					pObject->m_iCubeID = vTempContainer[index];
				}
			}
		}
	}
	
	size_t iNextIndex = { 0 };
	for (size_t i = 0; iNextIndex < dwNumElements; ++i) {
		unsigned char byte = vTempContainer[dwNumElements + i];
		unsigned char high = (byte >> 4) & 0x0F;
		unsigned char low = byte & 0x0F;

		m_pBlockMasks[iNextIndex] = high;
		m_vInfo[iNextIndex++].BlockMask = high;
		m_pBlockMasks[iNextIndex] = low;
		m_vInfo[iNextIndex++].BlockMask = low;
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
