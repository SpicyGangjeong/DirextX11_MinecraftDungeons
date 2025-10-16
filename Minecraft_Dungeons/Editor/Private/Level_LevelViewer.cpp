#include "pch.h"
#include "Level_LevelViewer.h"
#include "GameInstance.h"
#include "Terrain.h"
#include "DebugCamera.h"
#include "InfoInstance.h"
#include "Chunk.h"
#include "Chunk_Block.h"
#include "Chunk_Terrain.h"
#include "Marker.h"
#include "NaviDot.h"
#include "Cell.h"
#include "TriggerBox.h"


CLevel_LevelViewer::CLevel_LevelViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{

}

HRESULT CLevel_LevelViewer::Initialize()
{
	if (FAILED(Ready_Layer_Camera(LAYER_CAMERA))) {
		return E_FAIL;
	}
	Ready_Lights();
	m_descMarker.vRotationDegree = { 0.f, 0.f, 0.f };
	m_descTriggerBox.vScale = m_descMarker.vScale = { 1.f, 1.f, 1.f };
	return S_OK;
}

void CLevel_LevelViewer::Update(_float fTimeDelta)
{
	for (int i = 0; i < m_SelecetedDots.size(); ++i) {
		m_SelecetedDots[i]->Highlight(1);
	}
	KeyInput();
	Render_CellInfo();
	Render_MarkerInfo();
	Render_TriggerBoxInfo();
	Render_SaveLoadMenu();
	Render_Welcome();
}

HRESULT CLevel_LevelViewer::Render()
{
	SetWindowText(g_hWnd, TEXT("병합에디터레벨입니다"));
	return S_OK;
}
HRESULT CLevel_LevelViewer::Ready_Layer_BackGround(const _wstring& strLayerTag) 
{
	CTerrain::TERRAIN_DESC Desc = {};
	Desc.pCells = &m_PlacedCells;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CTerrain>(g_iStaticLevel, ENUM_CLASS(LEVEL::OBJECT), strLayerTag, &Desc, nullptr, (CGameObject**)(&m_pTerrain)))) {
		return E_FAIL;
	}
	return S_OK;
}
void CLevel_LevelViewer::Ready_Lights()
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
}
HRESULT CLevel_LevelViewer::Ready_Layer_Camera(const _wstring& strLayerTag)
{
	CDebugCamera::CAMERA_DEBUG_DESC			CameraDesc{};
	CameraDesc.fFovy = XMConvertToRadians(60.0f);
	CameraDesc.fNear = 0.1f;
	CameraDesc.fFar = 500.f;
	CameraDesc.vEye = { 0.f, 0.f, 0.f };
	CameraDesc.vAt = { 0.f, 0.f, 1.f };
	CameraDesc.fSpeedPerSec = 5.f;
	CameraDesc.fRotationPerSec = XMConvertToRadians(90.f);
	CameraDesc.fMouseSensor = 0.05f;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDebugCamera>(g_iStaticLevel, ENUM_CLASS(LEVEL::OBJECT), strLayerTag, &CameraDesc))) {
		return E_FAIL;
	}

	return S_OK;
}

void CLevel_LevelViewer::Render_Welcome()
{
	static _bool bWelcome = true;
	if (bWelcome) {
		GUI::Begin("option");
		GUI::InputText("SavePath", CInfoInstance::GetInstance()->m_szMapName, _MAX_PATH);
		if (GUI::Button("Load Chunk")) {
			bWelcome = false;
			LoadAsBinary();
		}
		if (GUI::Button("StartNav")) {
			Ready_Layer_BackGround(LAYER_BACKGROUND);
		}
		GUI::End();
	}
}

void CLevel_LevelViewer::PlaceDot()
{
	CNaviDot* pOut = { nullptr };
	_float3 vHittedPosition = {}; // 피킹의 위치
	if (nullptr == m_pSelectedTerrain) {
		return;
	}
	if (SUCCEEDED(m_pSelectedTerrain->PickingNearest(vHittedPosition))) { // 피킹에 성공한 터레인
		_uint iDotIndex = 0;
		m_Dots.shrink_to_fit();
		vector<CNaviDot*>::iterator iter = Find_Dot(iDotIndex, vHittedPosition);

		if (m_Dots.end() == iter) { // 도트가 사전에 없었다면
				
			if (true == CreateNewDot(vHittedPosition, pOut)) {
				return;
			}
		}
		else { // 도트가 사전에 있었다면
			if (nullptr != m_pSelectedMainDot) {
				if (m_pSelectedMainDot->Compare_Coord(vHittedPosition)) { // 지금 들고 있던 도트면
					return; // 나가기
				}
			}

			for (int i = 0; i < m_SelecetedDots.size(); ++i) {
				if (true == m_SelecetedDots[i]->Compare_Coord(vHittedPosition)) { // 3점도트에 들고 있던 도트면
					m_pSelectedMainDot = m_SelecetedDots[i]; // 메인도트를 갱신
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
	{
		vector<CNaviDot*>::iterator iter = m_Dots.begin();
		for (; iter != m_Dots.end();) {
			if ((*iter) == nullptr) {
				iter = m_Dots.erase(iter);
			}
			else {
				iter++;
			}
		}
		m_Dots.shrink_to_fit();
	}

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
}

void CLevel_LevelViewer::KeyInput()
{
	if (NOT(GUI::IsWindowFocused(ImGuiFocusedFlags_AnyWindow))) {
		if (m_pGameInstance->Key_Pressing(DIK_Z)) {
			if (m_pGameInstance->Mouse_Up(DIM_LBUTTON)) {
				_float3 vHittedPosition = {}; // 피킹의 위치
				for (int i = 0; i < m_GeneratedTerrain.size(); ++i) { // 모든 터레인을 순회
					if (SUCCEEDED(m_GeneratedTerrain[i]->PickingNearest(vHittedPosition))) { // 피킹에 성공한 터레인
						m_pSelectedTerrain = m_GeneratedTerrain[i];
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
				if (FAILED(m_pTerrain->IsPicked(m_descMarker.iCellIndex, m_descMarker.vTranslation))) {
					return;
				}
				unordered_map<_int, CMarker*>::iterator iter = m_Markers.find(m_descMarker.iCellIndex);
				if (m_Markers.end() == iter) {
					if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CMarker>(g_iStaticLevel,
						CURRENT_LEVEL, LAYER_MARKER, &m_descMarker, nullptr, (CGameObject**)(&m_pSelectedMarker)))) {
						assert(false);
						return;
					}
					m_Markers.emplace(m_descMarker.iCellIndex, m_pSelectedMarker);
				}
				else {
					m_pSelectedMarker = (*iter).second;
					m_descMarker = *m_pSelectedMarker->Get_MarkerDesc();
				}
			}
			if (m_pGameInstance->Mouse_Up(DIM_RBUTTON)) {
				if (FAILED(m_pTerrain->IsPicked(m_descTriggerBox.iCellIndex, m_descTriggerBox.vTranslation))) {
					return;
				}

				unordered_map<_int, CTriggerBox*>::iterator iter = m_Triggers.find(m_descTriggerBox.iCellIndex);
				if (m_Triggers.end() == iter) {
					if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CTriggerBox>(g_iStaticLevel,
						CURRENT_LEVEL, LAYER_TRIGGER, &m_descTriggerBox, nullptr, (CGameObject**)(&m_pSelectedTriggerBox)))) {
						assert(false);
						return;
					}
					m_Triggers.emplace(m_descTriggerBox.iCellIndex, m_pSelectedTriggerBox);
				}
				else {
					m_pSelectedTriggerBox = (*iter).second;
					m_descTriggerBox = *m_pSelectedTriggerBox->Get_TriggerBoxDesc();
				}
			}
		}
		else if (m_pGameInstance->Key_Pressing(DIK_LALT)) {
			if (nullptr == m_pTerrain) {
				return;
			}
			if (m_pGameInstance->Mouse_Up(DIM_LBUTTON)) {
				_float3 vPos = {};
				if (FAILED(m_pTerrain->IsPicked(m_iSelectedCell, vPos))) {
					return;
				}
			}
		}
		else {
			if (nullptr != m_pSelectedMainDot) {
				m_pSelectedMainDot->ExternKeyInput();
			}
		}
		if (m_pGameInstance->Key_Down(DIK_0)) {
			ToggleVisibleDot();
		}
		if (m_pGameInstance->Key_Down(DIK_MINUS)) {
			m_pTerrain->Change_PrimitiveTopology(D3D10_PRIMITIVE_TOPOLOGY_LINESTRIP);
		}
		if (m_pGameInstance->Key_Down(DIK_EQUALS)) {
			m_pTerrain->Change_PrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		}
	}
}

_bool CLevel_LevelViewer::EraseCell(_uint iCellIndex)
{
	if (iCellIndex == INT_MAX) {
		return false;
	}
	{
		SAFE_RELEASE(m_PlacedCells[iCellIndex]);
		m_PlacedCells.erase(m_PlacedCells.begin() + iCellIndex);
		for (_uint i = 0; i < m_PlacedCells.size(); ++i) {
			m_PlacedCells[i]->ReallocatedCellIndex(i);
		}
		m_iSelectedCell = INT_MAX;
	}
	{
		unordered_map<_int, CMarker*> newMarkers = {};
		unordered_map<_int, CMarker*>::iterator iter = m_Markers.begin();
		for (; iter != m_Markers.end(); ++iter) {
			if ((_uint)(*iter).first < iCellIndex) { // 삭제된 셀 인덱스보다 작은 놈이었으면 그대로 두고
				newMarkers.emplace((*iter).first, (*iter).second);
				continue;
			}
			else if ((_uint)(*iter).first == iCellIndex) { // 같은 놈이었으면 지우고
				(*iter).second->Set_Dead();
				m_pSelectedMarker = nullptr;
			}
			else { // 큰 인덱스였던 놈은 인덱스를 줄여준다
				CMarker* pMarker = (*iter).second;
				pMarker->SubtractIndex();
				newMarkers.emplace(pMarker->Get_MarkerDesc()->iCellIndex, pMarker);
			}
		} m_Markers = newMarkers;
	}
	{
		unordered_map<_int, CTriggerBox*> newBoxes = {};
		unordered_map<_int, CTriggerBox*>::iterator iter = m_Triggers.begin();
		for (; iter != m_Triggers.end(); ++iter) {
			if ((_uint)(*iter).first < iCellIndex) { // 삭제된 셀 인덱스보다 작은 놈이었으면 그대로 두고
				newBoxes.emplace((*iter).first, (*iter).second);
				continue;
			}
			else if ((_uint)(*iter).first == iCellIndex) { // 같은 놈이었으면 지우고
				(*iter).second->Set_Dead();
				m_pSelectedTriggerBox = nullptr;
			}
			else { // 큰 인덱스였던 놈은 인덱스를 줄여준다
				CTriggerBox* pBox = (*iter).second;
				pBox->SubtractIndex();
				newBoxes.emplace(pBox->Get_TriggerBoxDesc()->iCellIndex, pBox);
			}
		} m_Triggers = newBoxes;
	}



	return true;
}

void CLevel_LevelViewer::ReplaceDot(CNaviDot* pDot)
{
	if (FAILED(m_pSelectedMainDot->Set_Dead())) {
		// 못지우는 노드라면
	}
	_uint iIndex = 0;
	_float3 vPos = {}; XMStoreFloat3(&vPos, (pDot->Find_Component<CTransform>("Main_CTransform")->Get_State(STATE::POSITION)));
	m_Dots.erase(Find_Dot(iIndex, vPos)); // 사전에서 지우기
	m_SelecetedDots.clear();
	m_pSelectedMainDot = nullptr;
}

void CLevel_LevelViewer::ToggleVisibleDot()
{
	for (int i = 0; i < m_Dots.size(); ++i) {
		m_Dots[i]->Toggle_VisibleDot();
	}
}

HRESULT CLevel_LevelViewer::Render_SaveLoadMenu()
{
	if (GUI::Button("Save_Cells")) {
		SaveCellsAsBinary();
	}
	if (true == m_PlacedCells.empty()) {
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
	if (GUI::Button("Save_Markers")) {
		SaveMarkersAsBinary();
	}
	if (true == m_Markers.empty()) {
		if (GUI::Button("Load_Markers")) {
			LoadMarkersAsBinary();
		}
	}
	if (GUI::Button("Save_Triggers")) {
		SaveTriggerBoxAsBinary();
	}
	if (true == m_Triggers.empty()) {
		if (GUI::Button("Load_Triggers")) {
			LoadTriggerBoxAsBinary();
		}
	}
	return S_OK;
}

HRESULT CLevel_LevelViewer::Render_CellInfo()
{
	if (nullptr != m_pSelectedMainDot) {
		m_pSelectedMainDot->Describe_Entity();
		if (GUI::Button("ERASE_THIS_DOT") || m_pGameInstance->Key_Down(DIK_E)) {
			ReplaceDot(m_pSelectedMainDot);
		}
	}
	_uint iSize = (_uint)m_SelecetedDots.size();
	GUI::Begin("Dots");
	for (_uint i = 0; i < iSize; ++i) {
		m_SelecetedDots[i]->Describe_Entity();
	}
	if (iSize == 3) {
		if (GUI::Button("CreateCell") || (m_pGameInstance->Key_Pressing(DIK_LCONTROL) && m_pGameInstance->Key_Up(DIK_Q))) {
			_float3 vPos[3] = {};
			for (int i = 0; i < 3; ++i) {
				 XMStoreFloat3(&vPos[i], m_SelecetedDots[i]->Find_Component<CTransform>("Main_CTransform")->Get_State(STATE::POSITION));
			}
			CMyTools::CorrectTriangleToUpHead(vPos[0], vPos[1], vPos[2]);
			m_PlacedCells.push_back(CCell::Create(m_pDevice, m_pContext, vPos, (_uint)m_Dots.size()));
		}
	}
	if (NOT(m_PlacedCells.empty())) {
		if (m_iSelectedCell < m_PlacedCells.size()) {
			GUI::Text("%d", m_iSelectedCell);
			for (int i = 0; i < 3; ++i) {
				GUI::Text((*m_PlacedCells[m_iSelectedCell]).IsEnable(1 << i) ? "true\t" : "false\t");
				GUI::SameLine();
				if (GUI::Button(CInfoInstance::GetInstance()->m_szCellAttributes[i])) {
					(*m_PlacedCells[m_iSelectedCell]).IsEnable(1 << i) ?
						(*m_PlacedCells[m_iSelectedCell]).Disable_Attribute(1 << i) :
						(*m_PlacedCells[m_iSelectedCell]).Enable_Attribute(1 << i);
				}
			}
		}
		if (GUI::Button("EraseCell")) {
			EraseCell(m_iSelectedCell);
		}
	}
	GUI::End();
	return S_OK;
}
void CLevel_LevelViewer::Render_TriggerBoxInfo()
{
	if (nullptr != m_pSelectedTriggerBox) {
		GUI::Begin("Selected TriggerBox");
		m_pSelectedTriggerBox->Describe_Entity();
		if (GUI::Button("COPY")) {
			memset(m_descTriggerBox.strEventName, 0, sizeof(_char) * _MAX_PATH);
			m_descTriggerBox = *m_pSelectedTriggerBox->Get_TriggerBoxDesc();
		}
		if (GUI::Button("Delete")) {
			unordered_map<_int, CTriggerBox*>::iterator iter = m_Triggers.find(m_pSelectedTriggerBox->Get_TriggerBoxDesc()->iCellIndex);
			if (iter == m_Triggers.end()) {
				assert(false);
			}
			m_Triggers.erase(iter);
			m_pSelectedTriggerBox->Set_Dead();
			m_pSelectedTriggerBox = nullptr;
			GUI::End();
			return;
		}
		GUI::PushID(2);
		GUI::Text("Copied Desc");
		GUI::InputText("ActiveEvent", m_descTriggerBox.strEventName, _MAX_PATH); 
		GUI::PopID();
		GUI::End();
	}
	if (m_GeneratedEvents.size() > 0) {
		vector<const char*> items;
		items.reserve(m_GeneratedEvents.size());
		for (auto& eventName : m_GeneratedEvents)
			items.push_back(eventName.c_str());

		ImGui::ListBox("Triggers", &m_iCurrentTrigger, items.data(), (int)items.size());
	}
	static _char szEventName[_MAX_PATH] = "";
	GUI::InputText("InputEventName", szEventName, sizeof(_char) * _MAX_PATH); 
	if (NOT(m_GeneratedEvents.empty())) { if (GUI::Button("Down Event")) { strcpy_s(szEventName, _MAX_PATH, m_GeneratedEvents[m_iCurrentTrigger].c_str()); } }
	if (GUI::Button("GenerateEvent")) {
		m_GeneratedEvents.emplace_back(szEventName);
		memset(szEventName, 0, sizeof(_char) * _MAX_PATH);
	}
	if (GUI::Button("EraseEvent")) {
		m_GeneratedEvents.erase(m_GeneratedEvents.begin() + m_iCurrentTrigger);
	}
}
void CLevel_LevelViewer::Render_MarkerInfo()
{
	if (nullptr != m_pSelectedMarker) {
		GUI::Begin("Selected Marker");
		m_pSelectedMarker->Describe_Entity();
		if (GUI::Button("COPY")) {
			memset(m_descMarker.szActiveEventName, 0, sizeof(_char) * _MAX_PATH);
			m_descMarker = *m_pSelectedMarker->Get_MarkerDesc();
		}
		if (GUI::Button("Delete")) {
			unordered_map<_int, CMarker*>::iterator iter = m_Markers.find(m_pSelectedMarker->Get_MarkerDesc()->iCellIndex);
			if (iter == m_Markers.end()) {
				assert(false);
			}
			m_Markers.erase(iter);
			m_pSelectedMarker->Set_Dead();
			m_pSelectedMarker = nullptr;
			GUI::End();
			return;
		}
		GUI::PushID(1);
		GUI::Text("Copied Desc");
		GUI::InputText("ActiveEvent", m_descMarker.szActiveEventName, _MAX_PATH); if (NOT(m_GeneratedEvents.empty())) { GUI::SameLine(); if (GUI::Button("Insert Event")) { strcpy_s(m_descMarker.szActiveEventName, _MAX_PATH, m_GeneratedEvents[m_iCurrentTrigger].c_str()); } }
		GUI::Text("vPosition, %.1f , %.1f , %.1f ", m_descMarker.vTranslation.x, m_descMarker.vTranslation.y, m_descMarker.vTranslation.z);
		GUI::Text("vDegrees, %.1f , %.1f , %.1f ", m_descMarker.vRotationDegree.x, m_descMarker.vRotationDegree.y, m_descMarker.vRotationDegree.z);
		GUI::Text("iUnitCode, %d", m_descMarker.iUnitCode);
		GUI::Text("iUnitDescribe, %d", m_descMarker.iUnitDescribe);
		GUI::PopID();
		GUI::End();
	}
}
HRESULT CLevel_LevelViewer::LoadAsBinary()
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
			m_GeneratedTerrain.push_back(pPartObject);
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
		}
	}

	CloseHandle(hFile);

	return S_OK;
}

HRESULT CLevel_LevelViewer::SaveCellsAsBinary()
{
	_string temp = CInfoInstance::GetInstance()->m_szMapSavePath[0];
	temp.append(CInfoInstance::GetInstance()->m_szMapName);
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

	_uint iSize = (_uint)m_PlacedCells.size();
	WriteFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr);
	for (_uint i = 0; i < iSize; ++i) {
		if (FAILED(m_PlacedCells[i]->SaveAsBinary(hFile, dwByte))) {
			CloseHandle(hFile);
			return E_FAIL;
		}
	}


	CloseHandle(hFile);

	return S_OK;
}

HRESULT CLevel_LevelViewer::LoadCellsAsBinary()
{

	_string temp = CInfoInstance::GetInstance()->m_szMapSavePath[0];
	temp.append(CInfoInstance::GetInstance()->m_szMapName);
	temp.append(".cel");
	_wstring wstrPath = CMyTools::ToWstring(temp);

	m_pGameInstance->Load_Cells(wstrPath.c_str(), CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szMapName));

	vector<CCell*>* pCells = m_pGameInstance->Find_Cells(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szMapName));
	
	if (nullptr != pCells) {
		m_PlacedCells = *pCells;
	}

	if (FAILED(Ready_Layer_BackGround(LAYER_BACKGROUND))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_LevelViewer::SaveDotsAsBinary()
{
	_string temp = CInfoInstance::GetInstance()->m_szMapSavePath[0];
	temp.append(CInfoInstance::GetInstance()->m_szMapName);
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
	_string temp = CInfoInstance::GetInstance()->m_szMapSavePath[0];
	temp.append(CInfoInstance::GetInstance()->m_szMapName);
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

HRESULT CLevel_LevelViewer::SaveMarkersAsBinary()
{
	_string temp = CInfoInstance::GetInstance()->m_szMapSavePath[0];
	temp.append(CInfoInstance::GetInstance()->m_szMapName);
	temp.append(".mar");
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

	_uint iSize = (_uint)m_Markers.size();
	WriteFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr);
	for (pair<_int, CMarker*> pairMarker : m_Markers) {
		pairMarker.second->SaveAsBinary(hFile, dwByte);
	}

	CloseHandle(hFile);
	return S_OK;
}

HRESULT CLevel_LevelViewer::LoadMarkersAsBinary()
{
	_string temp = CInfoInstance::GetInstance()->m_szMapSavePath[0];
	temp.append(CInfoInstance::GetInstance()->m_szMapName);
	temp.append(".mar");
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
	m_Markers.reserve(iSize);
	CMarker* pMarker = { nullptr };
	for (_uint i = 0; i < iSize; ++i)
	{
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CMarker>(g_iStaticLevel, CURRENT_LEVEL, LAYER_MARKER, nullptr, nullptr, (CGameObject**)(&pMarker)))) {
			return E_FAIL;
		}
		pMarker->LoadAsBinary(hFile, dwByte);
		m_Markers.emplace(pMarker->Get_MarkerDesc()->iCellIndex, pMarker);
	}
	CloseHandle(hFile);
	return S_OK;
}

HRESULT CLevel_LevelViewer::SaveTriggerBoxAsBinary()
{
	{
		_string temp = CInfoInstance::GetInstance()->m_szMapSavePath[0];
		temp.append(CInfoInstance::GetInstance()->m_szMapName);
		temp.append(".trg");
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

		_uint iSize = {};
		iSize = (_uint)m_Triggers.size();
		WriteFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr);
		for (pair<_int, CTriggerBox*> pairTriggers : m_Triggers) {
			pairTriggers.second->SaveAsBinary(hFile, dwByte);
		}

		CloseHandle(hFile);
	}

	{
		_string temp = CInfoInstance::GetInstance()->m_szMapSavePath[0];
		temp.append(CInfoInstance::GetInstance()->m_szMapName);
		temp.append(".txt");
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

		_uint iSize = (_uint)m_GeneratedEvents.size();
		WriteFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr);
		for (const _string& strEventName : m_GeneratedEvents) {
			_uint istrLength = (_uint)strEventName.length();
			WriteFile(hFile, &istrLength, sizeof(_uint), &dwByte, nullptr);
			WriteFile(hFile, strEventName.c_str(), (DWORD)strEventName.length(), &dwByte, nullptr);
		}

		CloseHandle(hFile);
	}


	return S_OK;
}

HRESULT CLevel_LevelViewer::LoadTriggerBoxAsBinary()
{
	{
		_string temp = CInfoInstance::GetInstance()->m_szMapSavePath[0];
		temp.append(CInfoInstance::GetInstance()->m_szMapName);
		temp.append(".trg");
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
		m_Triggers.reserve(iSize);
		CTriggerBox* pTrigger = { nullptr };
		for (_uint i = 0; i < iSize; ++i)
		{
			if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CTriggerBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_TRIGGER, nullptr, nullptr, (CGameObject**)(&pTrigger)))) {
				return E_FAIL;
			}
			pTrigger->LoadAsBinary(hFile, dwByte);
			m_Triggers.emplace(pTrigger->Get_TriggerBoxDesc()->iCellIndex, pTrigger);
		}
		CloseHandle(hFile);
	}
	{
		_string temp = CInfoInstance::GetInstance()->m_szMapSavePath[0];
		temp.append(CInfoInstance::GetInstance()->m_szMapName);
		temp.append(".txt");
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
		m_GeneratedEvents.reserve(iSize);
		for (_uint i = 0; i < iSize; ++i) {
			_uint istrLength = {};
			_string strName = {};
			if (!ReadFile(hFile, &istrLength, sizeof(_uint), &dwByte, nullptr)) {
				return E_FAIL;
			}
			strName.resize(istrLength);
			if (!ReadFile(hFile, (void*)strName.data(), (DWORD)strName.length(), &dwByte, nullptr)) {
				return E_FAIL;
			}
			m_GeneratedEvents.emplace_back(strName);
		}
		CloseHandle(hFile);
	}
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
}
