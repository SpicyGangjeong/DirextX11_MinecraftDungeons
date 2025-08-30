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


CLevel_LevelViewer::CLevel_LevelViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID)
	: CLevel{ pDevice, pContext, ENUM_CLASS(eLevelID) }
{

}

HRESULT CLevel_LevelViewer::Initialize()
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

void CLevel_LevelViewer::Update(_float fTimeDelta)
{
	if (m_bWelcome) {
		Render_Welcome();
		return;
	}
	Render_Objects();

	Render_UnUsedTerrains();

	if (!m_bMapCreated) {
		Ready_Maps();
	}
	Render_UnusedMaps();
	Render_UsedBlockID();
}

HRESULT CLevel_LevelViewer::Render()
{
	SetWindowText(g_hWnd, TEXT("에디터레벨입니다"));
	return S_OK;
}

HRESULT CLevel_LevelViewer::Ready_Lights()
{


	return S_OK;
}

HRESULT CLevel_LevelViewer::Ready_Layer_BackGround(const _wstring& strLayerTag)
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CTerrain>(ENUM_CLASS(LEVEL::STATIC), ENUM_CLASS(LEVEL::OBJECT), strLayerTag))) {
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

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDebugCamera>(ENUM_CLASS(LEVEL::STATIC), ENUM_CLASS(LEVEL::OBJECT), strLayerTag, &CameraDesc))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CLevel_LevelViewer::Ready_Layer_Cubes(const _wstring& strLayerTag)
{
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
	GUI::End();
	return S_OK; 
}

HRESULT CLevel_LevelViewer::Render_UnUsedTerrains()
{
	return E_NOTIMPL;
}

HRESULT CLevel_LevelViewer::Render_UnusedMaps()
{
	return E_NOTIMPL;
}

HRESULT CLevel_LevelViewer::Render_UsedBlockID()
{
	for (pair<_uint, _uint> PairBlock : m_BlocksSet) {
		GUI::Text("%u, %u", PairBlock.first, PairBlock.second);
	}
	return S_OK;
}

void CLevel_LevelViewer::Ready_Terrains()
{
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
			CChunk::CHUNK_DESC Elements = {};
			// Terrain
			{
				if (((*iter).second.Size[0] - 1) * ((*iter).second.Size[2] - 1) == 0) {
					continue;
				}

				CChunk_Terrain* pObject = { nullptr };
				if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CChunk_Terrain>(ENUM_CLASS(LEVEL::STATIC),
					CURRENT_LEVEL, LAYER_FLOOR, nullptr, nullptr, reinterpret_cast<CGameObject**>(&pObject)))) {
					assert(false);
					return;
				}

				CVIBuffer_ChunkTerrain::VIBuffer_ChunkTerrain_Desc Desc = {
					(*iter).second.ubyteWalkableplane,
					//(*iter).second.ubyteHeightplane,
					{(*iter).second.Size[0], (*iter).second.Size[2]}
				};

				if (FAILED(pObject->Add_Component<CVIBuffer_ChunkTerrain>(ENUM_CLASS(LEVEL::STATIC),
					&pObject->m_pVIBufferCom, &Desc))) {
					assert(false);
					return;
				}
				m_pGeneratedTerrain.push_back(pObject);









				Elements.pTerrain = pObject;
			}

			// Block
			{
				vector<BLOCKINFO> vBlockContainer = {};
				CInformation::GetInstance()->Parse_Blocks((*iter).second, vBlockContainer);
				CChunk_Block* pObject = nullptr;
				if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CChunk_Block>(ENUM_CLASS(LEVEL::STATIC), CURRENT_LEVEL,
					LAYER_CUBE, nullptr, nullptr, reinterpret_cast<CGameObject**>(&pObject)))) {
					return;
				}
				pObject->m_Info = vBlockContainer;
				for (auto& iter : vBlockContainer) {
					if (m_BlocksSet.find(iter.BlockID) == m_BlocksSet.end()) {
						m_BlocksSet.emplace(iter.BlockID, 1);
					}
			 
					else {
						m_BlocksSet[iter.BlockID]++;
					}
				}
				m_pGeneratedBlocks.push_back(pObject);
				Elements.pBlocks = pObject;
			}

			if (Elements.pBlocks == nullptr || Elements.pTerrain == nullptr) {
				assert(false);
				continue;
			}
			// Chunk
			{
				CChunk* pObject = nullptr;
				Elements.vPosition = { (_float)(*iter).second.Pos[0], (_float)(*iter).second.Pos[1], (_float)(*iter).second.Pos[2], 1.f };
				if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CChunk>(ENUM_CLASS(LEVEL::STATIC), CURRENT_LEVEL,
					LAYER_CUBE, &Elements, nullptr, reinterpret_cast<CGameObject**>(&pObject)))) {
					return;
				}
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

HRESULT CLevel_LevelViewer::Render_Objects()
{
	m_pGameInstance->Render_Describe();
	GUI::Begin("Object_Option");
	// GUI::Button();
	GUI::End();
	return E_NOTIMPL;
}

HRESULT CLevel_LevelViewer::Load_Model(const _char* pModelFilePath)
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDummyObject>(ENUM_CLASS(LEVEL::STATIC), ENUM_CLASS(LEVEL::OBJECT), TEXT("Layer_DummyObject"), nullptr, nullptr, (CGameObject**)(&m_pSelectedObject)))) {
		return E_FAIL;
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
