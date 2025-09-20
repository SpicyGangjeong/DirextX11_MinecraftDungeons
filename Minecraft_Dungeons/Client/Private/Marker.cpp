#include "pch.h"
#include "Marker.h"
#include "GameInstance.h"
#include "Player.h"
#include "Skeleton.h"
#include "Zombie.h"
#include "Valtan.h"
#include "Layer.h"
#include "Portal.h"

CMarker::CMarker()
	:CBase()
	, m_pGameInstance(CGameInstance::GetInstance())
{
	SAFE_ADDREF(m_pGameInstance);
}

CMarker* CMarker::Create()
{
	return  new CMarker();
}

HRESULT CMarker::ParseToObject(vector<CCell*>*	pCells)
{
	HRESULT hr = E_FAIL;
	switch (m_Desc.iUnitCode)
	{
	case 0:
		hr = GenerateProps(pCells);
		break;
	case 1:
		hr = GeneratePlayer(pCells);
		break;
	case 2:
		hr = GenerateMonsters(pCells);
		break;
	case 3:
		hr = GeneratePortal(pCells);
		break; 
	case 4:
		hr = GenerateCamera(pCells);
		break;
	default:
		break;
	}
	return hr;
}

const MARKER_DESC* CMarker::Get_MarkerDesc()
{
	return &m_Desc;
}
HRESULT CMarker::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	if (!ReadFile(hFile, &m_Desc, sizeof(MARKER_DESC), &dwByte, nullptr)) {
		return E_FAIL;
	}
	return S_OK;
}
_bool CMarker::Compare_UnitCode(_int iCode)
{
	return m_Desc.iUnitCode == iCode;
}
HRESULT  CMarker::GenerateMonsters(vector<CCell*>* pCells)
{

	switch (MONSTER_DESC(m_Desc.iUnitDescribe))
	{
	case MONSTER_DESC::SKELECTON:
		//{
		//	CSkeleton* pMonster = { nullptr };
		//	CMarker::MARKER_PARSE_DESC MarkerDesc = {};
		//	MarkerDesc.vRotationDegree = m_Desc.vRotationDegree;
		//	MarkerDesc.vScale = m_Desc.vScale;
		//	MarkerDesc.vTranslation = m_Desc.vTranslation;
		//	MarkerDesc.iCurrentCellIndex = m_Desc.iCellIndex;
		//	MarkerDesc.pCells = pCells;
		//	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CSkeleton>(g_iStaticLevel, NEXT_LEVEL, LAYER_MONSTER, &MarkerDesc, nullptr, (CGameObject**)(&pMonster)))) {
		//		return E_FAIL;
		//	}
		//} 
		break;
	case MONSTER_DESC::ZOMBIE:
		//{
		//	CZombie* pMonster = { nullptr };
		//	CMarker::MARKER_PARSE_DESC MarkerDesc = {};
		//	MarkerDesc.vRotationDegree = m_Desc.vRotationDegree;
		//	MarkerDesc.vScale = m_Desc.vScale;
		//	MarkerDesc.vTranslation = m_Desc.vTranslation;
		//	MarkerDesc.iCurrentCellIndex = m_Desc.iCellIndex;
		//	MarkerDesc.pCells = pCells;
		//	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CZombie>(g_iStaticLevel, NEXT_LEVEL, LAYER_MONSTER, &MarkerDesc, nullptr, (CGameObject**)(&pMonster)))) {
		//		return E_FAIL;
		//	}
		//} 
		break;
	case MONSTER_DESC::VALTAN:
		{
		CValtan* pMonster = { nullptr };
		CMarker::MARKER_PARSE_DESC MarkerDesc = {};
		MarkerDesc.vRotationDegree = m_Desc.vRotationDegree;
		MarkerDesc.vScale = m_Desc.vScale;
		MarkerDesc.vTranslation = m_Desc.vTranslation;
		MarkerDesc.iCurrentCellIndex = m_Desc.iCellIndex;
		MarkerDesc.pCells = pCells;
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CValtan>(g_iStaticLevel, NEXT_LEVEL, LAYER_MONSTER, &MarkerDesc, nullptr, (CGameObject**)(&pMonster)))) {
			return E_FAIL;
		}
		} break;
	case MONSTER_DESC::REDSTONEMONSTROSITY:
		{

		} break;
		default:
			break;
	}
	return S_OK;
}
HRESULT  CMarker::GenerateProps(vector<CCell*>* pCells)
{
	return S_OK;
}
HRESULT  CMarker::GeneratePlayer(vector<CCell*>* pCells)
{
	CPlayer::PLAYER_DESC Desc = {};
	Desc.iCurrentCellIndex = m_Desc.iCellIndex;
	Desc.pCells = pCells;
	CPlayer* pPlayer = { nullptr };
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CPlayer>(g_iStaticLevel, NEXT_LEVEL, LAYER_PLAYER, &Desc, nullptr, (CGameObject**)(&pPlayer)))) {
		return E_FAIL;
	}
	_fmatrix WorldMatrix = XMMatrixAffineTransformation(XMLoadFloat3(&m_Desc.vScale), XMVectorZero(), XMQuaternionRotationRollPitchYawFromVector(XMLoadFloat3(&m_Desc.vRotationDegree)), XMLoadFloat3(&m_Desc.vTranslation));
	pPlayer->Get_Component<CTransform>()->Set_WorldMatrix(WorldMatrix);
	return S_OK;
}
HRESULT CMarker::GeneratePortal(vector<CCell*>* pCells)
{
	CPortal* pPortal = { nullptr };
	CMarker::MARKER_PARSE_DESC MarkerDesc = {};
	MarkerDesc.vRotationDegree = m_Desc.vRotationDegree;
	MarkerDesc.vScale = m_Desc.vScale;
	MarkerDesc.vTranslation = m_Desc.vTranslation;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CPortal>(g_iStaticLevel, NEXT_LEVEL, LAYER_PORTAL, &MarkerDesc, nullptr, (CGameObject**)(&pPortal)))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT  CMarker::GenerateCamera(vector<CCell*>* pCells)
{
	return S_OK;
}
void CMarker::Free()
{
	__super::Free();
	SAFE_RELEASE(m_pGameInstance);
}
