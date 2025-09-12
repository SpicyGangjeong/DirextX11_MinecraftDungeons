#include "pch.h"
#include "Level_LevelViewer.h"
#include "GameInstance.h"
#include "Terrain.h"
#include "DebugCamera.h"
#include "Material.h"
#include "Model.h"
#include "Mesh.h"
#include "DummyObject.h"
#include "Information.h"
#include "Chunk.h"
#include "Chunk_Block.h"
#include "Chunk_Terrain.h"
#include "Marker.h"
#include "NaviDot.h"
#include "Cell.h"


CLevel_LevelViewer::CLevel_LevelViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{

}

HRESULT CLevel_LevelViewer::Initialize()
{
	if (FAILED(Ready_Layer_Camera(LAYER_CAMERA))) {
		return E_FAIL;
	}
	return S_OK;
}

void CLevel_LevelViewer::Update(_float fTimeDelta)
{
	for (int i = 0; i < m_SelecetedDots.size(); ++i) {
		m_SelecetedDots[i]->Highlight(1);
	}
	for (int i = 0; i < m_pGeneratedTerrain.size(); ++i) {
	}
	Describe_CombinedChunk();
	Describe_SelectedChunk();
	KeyInput();
	Render_CellInfo();
	Render_SaveLoadMenu();
	if (m_bWelcome) {
		Render_Welcome();
		return;
	}
	if (!m_bMapCreated) {
		Ready_Maps();
		return;
	}
	Render_UsedBlockID();
}

HRESULT CLevel_LevelViewer::Render()
{
	SetWindowText(g_hWnd, TEXT("에디터레벨입니다"));
	return S_OK;
}
HRESULT CLevel_LevelViewer::Ready_Layer_BackGround(const _wstring& strLayerTag) 
{
	CTerrain::TERRAIN_DESC Desc = {};
	Desc.pCells = &m_pCells;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CTerrain>(g_iStaticLevel, ENUM_CLASS(LEVEL::OBJECT), strLayerTag, &Desc, nullptr, (CGameObject**)(&m_pTerrain)))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT CLevel_LevelViewer::Ready_Layer_Camera(const _wstring& strLayerTag)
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

HRESULT CLevel_LevelViewer::Render_Welcome()
{
	GUI::Begin("option");
	if (GUI::Button("Load Object Binary")) {
		m_bWelcome = false;

		_char szPath[MAX_PATH] = {};
		strcpy_s(szPath, CInformation::GetInstance()->m_szLevelPaths[0]);
		strcat_s(szPath, m_szLevelName);
		CInformation::GetInstance()->DecodeJson_Level(szPath);
	}
	GUI::InputText("SavePath", m_szMapName, _MAX_PATH);
	if (GUI::Button("Load Chunk")) {
		LoadAsBinary();
		
		//if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CMarker>(g_iStaticLevel,
		//	CURRENT_LEVEL, LAYER_CUBE, nullptr, nullptr, reinterpret_cast<CGameObject**>(&m_pTemplateMarker)))) {
		//	assert(false);
		//	return E_FAIL;
		//}
		//m_pSelectedMarker = m_pTemplateMarker;
	}
	if (GUI::Button("StartNav")) {
		Ready_Layer_BackGround(LAYER_BACKGROUND);
	}
	GUI::End();
	return S_OK; 
}

HRESULT CLevel_LevelViewer::Describe_SelectedChunk()
{
	static int item_current = 0;
	GUI::Begin("Selected_Chunk");
	if (nullptr != m_pSelectedChunk) {
		m_pSelectedChunk->Describe_Entity();
		GUI::InputText("SavePath", m_szMapName, _MAX_PATH);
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

HRESULT CLevel_LevelViewer::Render_Log()
{
	GUI::Begin("LOG");
	GUI::Text(item_Log.c_str());
	GUI::End();
	return S_OK;
}

void CLevel_LevelViewer::PlaceDot()
{
	CNaviDot* pOut = { nullptr };
	_float3 vHittedPosition = {}; // 피킹의 위치
	for (int i = 0; i < m_pGeneratedTerrain.size(); ++i) { // 모든 터레인을 순회
		if (SUCCEEDED(m_pGeneratedTerrain[i]->PickingNearest(vHittedPosition))) { // 피킹에 성공한 터레인
			_uint iDotIndex = 0;
			vector<CNaviDot*>::iterator iter = Find_Dot(iDotIndex, vHittedPosition);

			if (m_Dots.end() == iter) { // 도트가 사전에 없었다면
				
				if (true == CreateNewDot(vHittedPosition, pOut)) {
					return;
				}
			}
			else { // 도트가 사전에 있었다면
				if (nullptr != m_pSelectedMainDot) {
					if (m_pSelectedMainDot->Compare_Coord(vHittedPosition)) { // 지금 들고 있던 도트면
						item_Log.append("m_pSelectedMainDot\n");
						return; // 나가기
					}
				}

				for (int i = 0; i < m_SelecetedDots.size(); ++i) {
					if (true == m_SelecetedDots[i]->Compare_Coord(vHittedPosition)) { // 3점도트에 들고 있던 도트면
						m_pSelectedMainDot = m_SelecetedDots[i]; // 메인도트를 갱신
						item_Log.append("m_vDotPos\n");
						return;
					}
				}

				// 뭔가 들고 있지 않았다면 선택하기
				m_pSelectedMainDot = (*iter);
				m_SelecetedDots.push_back((*iter)); // 3점도트 갱신 (삼각형 생성용 )
				if (3 < m_SelecetedDots.size()) { // 초과시 비우기
					m_SelecetedDots.pop_front();
				}

			}
			
		}
	}
}

bool CLevel_LevelViewer::CreateNewDot(const _float3& vNewPos, CNaviDot*& pOut)
{
	// 새로운 도트를 만듬
	CNaviDot::NAVIDOT_DESC Desc = { vNewPos };
	m_pGameInstance->Add_GameObject_ToLayer<CNaviDot>(g_iStaticLevel,
		CURRENT_LEVEL, LAYER_DOT, &Desc, nullptr, (CGameObject**)&pOut);
	if (nullptr == pOut) {
		assert(false);
		return true;
	}

	m_Dots.push_back(pOut); // 사전 갱신
	m_pSelectedMainDot = pOut; // 메인도트 갱신
	m_SelecetedDots.push_back(pOut); // 3점도트 갱신 (삼각형 생성용 )
	if (3 < m_SelecetedDots.size()) { // 초과시 비우기
		m_SelecetedDots.pop_front();
	}
	return false;
}

vector<class CNaviDot*>::iterator CLevel_LevelViewer::Find_Dot(_uint& iIndex, _float3& vHittedPosition)
{
	vector<CNaviDot*>::iterator iter = find_if(m_Dots.begin(), m_Dots.end(), [&](CNaviDot* pDot)->_bool {
		if (true == pDot->Compare_Coord(vHittedPosition)) {
			return true;
		}
		++iIndex;
		return false;
	});
	return iter;
}

void CLevel_LevelViewer::KeyInput()
{
	Render_Log();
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
	else if (m_pGameInstance->Key_Pressing(DIK_LCONTROL)) {
		if (m_pGameInstance->Mouse_Up(DIM_LBUTTON)) {
			PlaceDot();
		}
	}
	else if (m_pGameInstance->Key_Pressing(DIK_LSHIFT)) {
		if (nullptr == m_pTerrain) {
			return;
		}
		if (m_pGameInstance->Mouse_Up(DIM_LBUTTON)) {
			MARKER_DESC DescMarker = {};
			if (FAILED(m_pTerrain->IsPicked(DescMarker.iCellIndex, DescMarker.vTranslation))) {
				return;
			}
			unordered_map<_int, CMarker*>::iterator iter = m_Markers.find(DescMarker.iCellIndex);
			if (m_Markers.end() == iter) {
				XMStoreFloat4(&DescMarker.vRotationQuaternion, XMQuaternionIdentity());
				DescMarker.vScale = { 1.f, 1.f, 1.f };
				if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CMarker>(g_iStaticLevel, CURRENT_LEVEL, LAYER_MARKER, &DescMarker, nullptr, (CGameObject**)(&m_pSelectedMarker)))) {
					assert(false);
					return;
				}
				m_Markers.emplace(DescMarker.iCellIndex, m_pSelectedMarker);
			}
			else {
				m_pSelectedMarker = (*iter).second;
			}

		}
	}
}

void CLevel_LevelViewer::ReplaceDot(CNaviDot* pDot)
{
	if (FAILED(m_pSelectedMainDot->Set_Dead())) {
		// 못지우는 노드라면
	}
	_uint iIndex = 0;
	_float3 vPos = {}; XMStoreFloat3(&vPos, (pDot->Get_Component<CTransform>()->Get_State(STATE::POSITION)));
	m_Dots.erase(Find_Dot(iIndex, vPos)); // 사전에서 지우기
	m_SelecetedDots.clear();
	m_pSelectedMainDot = nullptr;
}

HRESULT CLevel_LevelViewer::Render_UsedBlockID()
{
	GUI::Text("Blocks");
	for (pair<_uint, _uint> PairBlock : m_BlocksSet) {
		GUI::Text("%u, %u", PairBlock.first, PairBlock.second);
	}
	return S_OK;
}

HRESULT CLevel_LevelViewer::Render_SaveLoadMenu()
{
	if (GUI::Button("Save_Cells")) {
		SaveCellsAsBinary();
	}
	if (true == m_pCells.empty()) {
		if (GUI::Button("Load_Cells")) {
			LoadCellsAsBinary();
		}
	}
	if (GUI::Button("Save_Dots")) {
		SaveDotsAsBinary();
	}
	if (true == m_Dots.empty()) {
		if (GUI::Button("Load_Dots")) {
			LoadDotsAsBinary();
		}
	}
	return S_OK;
}

HRESULT CLevel_LevelViewer::Render_CellInfo()
{
	if (nullptr != m_pSelectedMainDot) {
		m_pSelectedMainDot->Describe_Entity();
		if (GUI::Button("ERASE_THIS_DOT")) {
			ReplaceDot(m_pSelectedMainDot);
		}
	}
	_uint iSize = (_uint)m_SelecetedDots.size();
	GUI::Begin("Dots");
	for (_uint i = 0; i < iSize; ++i) {
		m_SelecetedDots[i]->Describe_Entity();
	}
	if (iSize == 3) {
		if (GUI::Button("CreateCell")) {
			_float3 vPos[3] = {};
			for (int i = 0; i < 3; ++i) {
				 XMStoreFloat3(&vPos[i], m_SelecetedDots[i]->Get_Component<CTransform>()->Get_State(STATE::POSITION));
			}
			CMyTools::CorrectTriangleToUpHead(vPos[0], vPos[1], vPos[2]);
			m_pCells.push_back(CCell::Create(m_pDevice, m_pContext, vPos, m_iCellIndex++));
		}
	}
	if (NOT(m_pCells.empty())) {
		if (GUI::Button("EraseLastCell")) {
			SAFE_RELEASE(m_pCells.back());
			m_pCells.pop_back();
			m_iCellIndex--;
		}
	}
	GUI::End();
	return S_OK;
}

void CLevel_LevelViewer::Ready_Maps()
{
	map<_string, ObjectGroupMember>* pMember = &CInformation::GetInstance()->m_ObjectGroupMember;
	GUI::Begin(m_szLevelName);
	if (GUI::Button("Create_Maps")) {
		m_bMapCreated = true;
		m_pGeneratedBlocks.reserve(pMember->size());
		m_pGeneratedTerrain.reserve(pMember->size());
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

				if (FAILED(pPartObject->Add_Component<CVIBuffer_ChunkTerrain>(g_iStaticLevel,
					&pPartObject->m_pVIBufferCom, &VIDesc))) {
					assert(false);
					return;
				}
				m_pGeneratedTerrain.push_back(pPartObject);


				chunkDesc.m_pTerrain_Height = pPartObject;
			}

			// Block
			{
				vector<BLOCKINFO> vBlockContainer = {};
				CInformation::GetInstance()->Parse_Blocks((*iter).second, vBlockContainer);
				CChunk_Block::CHUNKBLOCK_DESC Desc = {};
				Desc.pParentTransform = nullptr;
				CChunk_Block* pPartObject = m_pGameInstance->Clone_Prototype<CChunk_Block>(g_iStaticLevel, &Desc, nullptr);
				if (nullptr == pPartObject) {
					assert(false);
					return;
				}
				pPartObject->Set_Info(vBlockContainer);
				for (auto& iter : vBlockContainer) {
					if (m_BlocksSet.find(iter.BlockID) == m_BlocksSet.end()) {
						m_BlocksSet.emplace(iter.BlockID, 1);
					}
					else {
						m_BlocksSet[iter.BlockID]++;
					}
				}
				m_pGeneratedBlocks.push_back(pPartObject);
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
				m_strTemplateChunks.push_back((*iter).first.c_str());
			}
		}


	}
	else {
		for (map<_string, ObjectGroupMember>::iterator iter = (*pMember).begin(); iter != (*pMember).end(); ++iter) {
			GUI::Text((*iter).first.c_str());
		}
	}
	GUI::End();
	return;
}

HRESULT CLevel_LevelViewer::Describe_CombinedChunk()
{
	GUI::Begin("Chunk_Option");
	static _int ChunkID = 0;
	vector<CChunk*>::iterator iter = m_CombinedChunk.begin();
	for (; iter != m_CombinedChunk.end(); ++iter) {
		GUI::PushID(ChunkID++);
		(*iter)->Describe_Entity();
		GUI::PopID();
	}

	GUI::End();
	return E_NOTIMPL;
}

HRESULT CLevel_LevelViewer::SaveAsBinary()
{
	_string temp = CInformation::GetInstance()->m_szMapSavePath[0];
	temp.append(m_szMapName);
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

HRESULT CLevel_LevelViewer::LoadAsBinary()
{
	_string temp = CInformation::GetInstance()->m_szMapSavePath[0];
	temp.append(m_szMapName);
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
			m_pGeneratedTerrain.push_back(pPartObject);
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
			m_pGeneratedBlocks.push_back(pPartObject);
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
		}
	}

	CloseHandle(hFile);

	return S_OK;
}

HRESULT CLevel_LevelViewer::SaveCellsAsBinary()
{
	_string temp = CInformation::GetInstance()->m_szMapSavePath[0];
	temp.append(m_szMapName);
	temp.append(".cel");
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

	_uint iSize = (_uint)m_pCells.size();
	WriteFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr);
	for (_uint i = 0; i < iSize; ++i) {
		if (FAILED(m_pCells[i]->SaveAsBinary(hFile, dwByte))) {
			CloseHandle(hFile);
			return E_FAIL;
		}
	}


	CloseHandle(hFile);

	return S_OK;
}

HRESULT CLevel_LevelViewer::LoadCellsAsBinary()
{

	_string temp = CInformation::GetInstance()->m_szMapSavePath[0];
	temp.append(m_szMapName);
	temp.append(".cel");
	_wstring wstrPath = CMyTools::ToWstring(temp);

	m_pGameInstance->Load_Cells(wstrPath.c_str(), CMyTools::ToWstring(m_szMapName));

	m_pCells = *m_pGameInstance->Find_Cells(CMyTools::ToWstring(m_szMapName));

	for (auto& pCell : m_pCells) {
		SAFE_ADDREF(pCell);
	}
	if (FAILED(Ready_Layer_BackGround(LAYER_BACKGROUND))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_LevelViewer::SaveDotsAsBinary()
{
	_string temp = CInformation::GetInstance()->m_szMapSavePath[0];
	temp.append(m_szMapName);
	temp.append(".dot");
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

	_uint iSize = (_uint)m_Dots.size();
	WriteFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr);
	for (_uint i = 0; i < iSize; ++i) {
		m_Dots[i]->SaveAsBinary(hFile, dwByte);
	}

	CloseHandle(hFile);

	return S_OK;
}

HRESULT CLevel_LevelViewer::LoadDotsAsBinary()
{
	_string temp = CInformation::GetInstance()->m_szMapSavePath[0];
	temp.append(m_szMapName);
	temp.append(".dot");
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
	m_Dots.reserve(iSize);
	_vector vPos = {};
	CNaviDot* pDot = { nullptr };
	_float3 vNewPos = {};
	for (_uint i = 0; i < iSize; ++i)
	{
		if (!ReadFile(hFile, &vPos, sizeof(_vector), &dwByte, nullptr)) {
			return E_FAIL;
		}
		XMStoreFloat3(&vNewPos, vPos);
		CreateNewDot(vNewPos, pDot);
	}
	CloseHandle(hFile);

	return S_OK;
}

CLevel_LevelViewer* CLevel_LevelViewer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
{
	CLevel_LevelViewer* pInstance = new CLevel_LevelViewer(pDevice, pContext, eLevelID);

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created : CLevel_LevelViewer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CLevel_LevelViewer::Free()
{
	__super::Free();
	SAFE_RELEASE(m_pSelectedChunk);
	for (auto& pCell : m_pCells) {
		SAFE_RELEASE(pCell);
	}
	m_pCells.clear();
}
