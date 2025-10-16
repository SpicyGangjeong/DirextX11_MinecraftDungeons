#include "pch.h"
#include "Level_MapViewer.h"
#include "GameInstance.h"
#include "InfoInstance.h"
#include "Chunk.h"
#include "Chunk_Block.h"
#include "Chunk_Terrain.h"
#include "DebugCamera.h"



CLevel_MapViewer::CLevel_MapViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{
}

HRESULT CLevel_MapViewer::Initialize()
{
	if (FAILED(Ready_Layer_Camera(LAYER_CAMERA))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Layer_Lights(LAYER_BACKGROUND))) {
		return E_FAIL;
	}
	return S_OK;
}

void CLevel_MapViewer::Update(_float fTimeDelta)
{
	Describe_CombinedChunk();
	Describe_SelectedChunk();
	KeyInput();
	Render_Welcome();
	Render_UsedBlockID();
}

HRESULT CLevel_MapViewer::Render()
{
	SetWindowText(g_hWnd, TEXT("맵에디터레벨입니다"));
	return S_OK;
}
void CLevel_MapViewer::Render_Welcome()
{
	static _bool bWelcome = true;
	if (bWelcome) {
		GUI::Begin("option");
		GUI::InputText("SavePath", CInfoInstance::GetInstance()->m_szMapName, _MAX_PATH);
		if (GUI::Button("Load Json")) {
			bWelcome = false;
			_char szPath[MAX_PATH] = {};
			strcpy_s(szPath, CInfoInstance::GetInstance()->m_szLevelPaths[0]);
			strcat_s(szPath, m_szLevelName);
			CInfoInstance::GetInstance()->DecodeJson_Level(szPath);
			Ready_Maps();
		}
		if (GUI::Button("Load Chunk")) {
			LoadAsBinary();
		}
		GUI::End();
	}
}

HRESULT CLevel_MapViewer::Render_UsedBlockID()
{
	GUI::Text("Blocks");
	for (pair<_uint, _uint> PairBlock : m_BlocksMap) {
		GUI::Text("%u, %u", PairBlock.first, PairBlock.second);
	}
	return S_OK;
}

void CLevel_MapViewer::KeyInput() {

	if (m_pGameInstance->Key_Pressing(DIK_LALT)) {
		if (m_pGameInstance->Mouse_Up(DIM_LBUTTON)) {
			for (map<_string, CChunk*>::iterator iter = m_TemplateChunk.begin();
				iter != m_TemplateChunk.end(); ++iter) {
				CChunk* pObject = (*iter).second;
				if (SUCCEEDED(pObject->IsPicked())) {
					SAFE_RELEASE(m_pSelectedChunk);
					m_pSelectedChunk = pObject;
					SAFE_ADDREF(m_pSelectedChunk);
					break;
				}
			}
			for (vector<CChunk*>::iterator iter = m_CombinedChunk.begin();
				iter != m_CombinedChunk.end(); ++iter) {
				CChunk* pObject = (*iter);
				if (SUCCEEDED(pObject->IsPicked())) {
					SAFE_RELEASE(m_pSelectedChunk);
					m_pSelectedChunk = pObject;
					SAFE_ADDREF(m_pSelectedChunk);
					break;
				}
			}
		}
	}
}


void CLevel_MapViewer::Ready_Maps()
{
	map<_string, ObjectGroupMember>* pMember = &CInfoInstance::GetInstance()->m_ObjectGroupMember;
	for (map<_string, ObjectGroupMember>::iterator iter = (*pMember).begin(); iter != (*pMember).end(); ++iter) {
		CChunk::CHUNK_DESC chunkDesc = {};
		// Terrain
		{
			if (((*iter).second.Size[0] - 1) * ((*iter).second.Size[2] - 1) == 0) {
				continue;
			}

			CChunk_Terrain::CHUNKTERRAIN_DESC Desc = {};
			Desc.fY = (_float)(*iter).second.Y + 0.5f;
			Desc.pParentTransform = nullptr;

			CChunk_Terrain* pPartObject = m_pGameInstance->Clone_Prototype<CChunk_Terrain>(g_iStaticLevel, &Desc, nullptr);
			if (nullptr == pPartObject) {
				assert(false);
				return;
			}

			CVIBuffer_ChunkTerrain::VIBuffer_ChunkTerrain_Desc VIDesc = {
				//(*iter).second.ubyteWalkableplane,
				(*iter).second.ubyteHeightplane,
				(_uint)(*iter).second.Size[0], (_uint)(*iter).second.Size[1], (_uint)(*iter).second.Size[2]
			};

			if (FAILED(pPartObject->Add_Component<CVIBuffer_ChunkTerrain>("CVIBuffer_ChunkTerrain", g_iStaticLevel,
				&pPartObject->m_pVIBufferCom, &VIDesc))) {
				assert(false);
				return;
			}


			chunkDesc.m_pTerrain_Height = pPartObject;
		}

		// Block
		{
			vector<BLOCKINFO> vBlockContainer = {};
			CInfoInstance::GetInstance()->Parse_Blocks((*iter).second, vBlockContainer);
			CChunk_Block::CHUNKBLOCK_DESC Desc = {};
			Desc.pParentTransform = nullptr;
			Desc.vBlockContainer = vBlockContainer;
			CChunk_Block* pPartObject = m_pGameInstance->Clone_Prototype<CChunk_Block>(g_iStaticLevel, &Desc, nullptr);
			if (nullptr == pPartObject) {
				assert(false);
				return;
			}
			for (auto& iter : vBlockContainer) {
				if (m_BlocksMap.find(iter.BlockID) == m_BlocksMap.end()) {
					m_BlocksMap.emplace(iter.BlockID, 1);
				}
				else {
					m_BlocksMap[iter.BlockID]++;
				}
			}
			chunkDesc.pBlocks = pPartObject;
		}

		if (chunkDesc.pBlocks == nullptr || chunkDesc.m_pTerrain_Height == nullptr) {
			assert(false);
			continue;
		}
		// Chunk
		{
			CChunk* pObject = nullptr;
			chunkDesc.vPosition = { (_float)(*iter).second.Pos[0], (_float)(*iter).second.Pos[1], (_float)(*iter).second.Pos[2], 1.f };
			chunkDesc.vScale = { (_float)(*iter).second.Size[0], (_float)(*iter).second.Size[1], (_float)(*iter).second.Size[2] };
			chunkDesc.strPathWithID = (*iter).first;
			if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CChunk>(g_iStaticLevel, CURRENT_LEVEL,
				LAYER_CUBE, &chunkDesc, nullptr, reinterpret_cast<CGameObject**>(&pObject)))) {
				return;
			}
			m_TemplateChunk.emplace((*iter).first.c_str(), pObject);
		}
	}


	return;
}

HRESULT CLevel_MapViewer::SaveAsBinary()
{
	_string temp = CInfoInstance::GetInstance()->m_szMapSavePath[0];
	temp.append(CInfoInstance::GetInstance()->m_szMapName);
	temp.append(".bin");
	_wstring wstrPath = CMyTools::ToWstring(temp);
	HANDLE	hFile = CreateFile(wstrPath.c_str(),
		GENERIC_WRITE, NULL,
		NULL, CREATE_ALWAYS,
		FILE_ATTRIBUTE_NORMAL, NULL
	);

	if (hFile == INVALID_HANDLE_VALUE)
	{
		MessageBox(g_hWnd, wstrPath.c_str(), _T(" Save Fail"), MB_OK);
		return E_FAIL;
	}

	DWORD	dwByte(0);

	_uint iSize = (_uint)m_CombinedChunk.size();
	WriteFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr);
	for (_uint i = 0; i < iSize; ++i) {
		if (FAILED(m_CombinedChunk[i]->SaveAsBinary(hFile, dwByte))) {
			return E_FAIL;
		}
	}
	CloseHandle(hFile);

	MessageBox(g_hWnd, wstrPath.c_str(), _T("성공"), MB_OK);

	return S_OK;
}


HRESULT CLevel_MapViewer::Describe_SelectedChunk()
{
	static int item_current = 0;
	GUI::Begin("Selected_Chunk");
	if (nullptr != m_pSelectedChunk) {
		m_pSelectedChunk->Describe_Entity();
		GUI::InputText("SavePath", CInfoInstance::GetInstance()->m_szMapName, _MAX_PATH);
		if (GUI::Button("Add_CombinedGroup")) {
			m_CombinedChunk.push_back(m_pSelectedChunk);
		}
		if (GUI::Button("Save_SelectedChunk")) {
			SaveAsBinary();
		}

	}
	GUI::End();
	return S_OK;
}
HRESULT CLevel_MapViewer::Describe_CombinedChunk()
{
	GUI::Begin("Chunk_Option");
	static _int ChunkID = 0;
	ChunkID = 0;
	vector<CChunk*>::iterator iter = m_CombinedChunk.begin();
	for (; iter != m_CombinedChunk.end();) {
		GUI::PushID(ChunkID++);
		(*iter)->Describe_Entity();
		if (GUI::Button("EraseThis")) {
			(*iter)->Set_Dead();
			iter = m_CombinedChunk.erase(iter);
			SAFE_RELEASE(m_pSelectedChunk);
			m_pSelectedChunk = nullptr;
		}
		else {
			++iter;
		}
		GUI::PopID();
	}

	GUI::End();
	return E_NOTIMPL;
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

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDebugCamera>(g_iStaticLevel, ENUM_CLASS(LEVEL::OBJECT), strLayerTag, &CameraDesc))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_MapViewer::Ready_Layer_Lights(const _wstring& strLayerTag)
{
	LIGHT_DESC			LightDesc{};

	LightDesc.eType = LIGHT::DIRECTIONAL;
	LightDesc.vDiffuse = _float4(0.5f, 0.5f, 0.5f, 1.f);
	LightDesc.vAmbient = _float4(0.2f, 0.2f, 0.2f, 1.f);
	LightDesc.vSpecular = _float4(1.f, 1.f, 1.f, 1.f);
	LightDesc.vDirection = _float4(1.f, -1.f, 1.f, 0.f);

	m_pGameInstance->Add_Light(LightDesc);

	LightDesc.eType = LIGHT::POINT;
	LightDesc.vDiffuse = _float4(1.f, 0.0f, 0.f, 1.f);
	LightDesc.vAmbient = _float4(0.4f, 0.2f, 0.2f, 1.f);
	LightDesc.vSpecular = LightDesc.vDiffuse;
	LightDesc.vPosition = _float4(20.f, 5.f, 20.f, 1.f);
	LightDesc.fRange = 10.f;

	m_pGameInstance->Add_Light(LightDesc);

	LightDesc.eType = LIGHT::POINT;
	LightDesc.vDiffuse = _float4(0.f, 1.f, 0.f, 1.f);
	LightDesc.vAmbient = _float4(0.2f, 0.4f, 0.2f, 1.f);
	LightDesc.vSpecular = LightDesc.vDiffuse;
	LightDesc.vPosition = _float4(30.f, 5.f, 20.f, 1.f);
	LightDesc.fRange = 10.f;

	m_pGameInstance->Add_Light(LightDesc);
	return S_OK;
}

HRESULT CLevel_MapViewer::LoadAsBinary()
{
	_string temp = CInfoInstance::GetInstance()->m_szMapSavePath[0];
	temp.append(CInfoInstance::GetInstance()->m_szMapName);
	temp.append(".bin");
	_wstring wstrPath = CMyTools::ToWstring(temp);
	HANDLE	hFile = CreateFile(wstrPath.c_str(),
		GENERIC_READ, NULL,
		NULL, OPEN_EXISTING,
		FILE_ATTRIBUTE_NORMAL, NULL
	);

	if (hFile == INVALID_HANDLE_VALUE)
	{
		MessageBox(g_hWnd, wstrPath.c_str(), _T(" Load Fail"), MB_OK);
		return E_FAIL;
	}

	DWORD	dwByte(0);

	_uint iSize = {};
	if (!ReadFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr)) {
		return E_FAIL;
	}
	for (_uint i = 0; i < iSize; ++i) {
		CChunk::CHUNK_DESC chunkDesc = {};
		{// Terrain
			CChunk_Terrain::CHUNKTERRAIN_DESC Desc = {};
			Desc.pParentTransform = nullptr;

			CChunk_Terrain* pPartObject = m_pGameInstance->Clone_Prototype<CChunk_Terrain>(g_iStaticLevel, &Desc, nullptr);
			if (nullptr == pPartObject) {
				assert(false);
				return E_FAIL;
			}

			chunkDesc.m_pTerrain_Height = pPartObject;
		}
		{// Block
			CChunk_Block::CHUNKBLOCK_DESC Desc = {};
			Desc.pParentTransform = nullptr;
			CChunk_Block* pPartObject = m_pGameInstance->Clone_Prototype<CChunk_Block>(g_iStaticLevel, &Desc, nullptr);
			if (nullptr == pPartObject) {
				assert(false);
				return E_FAIL;
			}
			chunkDesc.pBlocks = pPartObject;
		}
		{// Chunk
			CChunk* pChunk = nullptr;
			if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CChunk>(g_iStaticLevel, CURRENT_LEVEL,
				LAYER_CUBE, &chunkDesc, nullptr, reinterpret_cast<CGameObject**>(&pChunk)))) {
				return E_FAIL;
			}
			if (FAILED(pChunk->LoadAsBinary(hFile, dwByte))) {
				return E_FAIL;
			}
			m_CombinedChunk.push_back(pChunk);
			chunkDesc.pBlocks->Fill_BlockMap(&m_BlocksMap);
		}
	}

	CloseHandle(hFile);

	return S_OK;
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
	SAFE_RELEASE(m_pSelectedChunk);
}
