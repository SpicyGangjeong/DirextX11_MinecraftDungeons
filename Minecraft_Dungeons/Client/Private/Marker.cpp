#include "pch.h"
#include "Marker.h"
#include "GameInstance.h"
#include "InfoInstance.h"
#include "Player.h"
#include "Skeleton.h"
#include "Zombie.h"
#include "Valtan.h"
#include "Layer.h"
#include "Portal.h"
#include "MobSpawner.h"
#include "TriggerBox.h"
#include "FirePillar.h"
#include "EffectGroup_ReviveZone.h"
#include "FixedCamera_Container.h"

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
HRESULT CMarker::Ready(vector<CCell*>* pCells, const vector<CTriggerBox*>* pTriggerBoxes)
{
	if (3 == m_Desc.iUnitCode && 1 == m_Desc.iUnitDescribe) {
		Create_Effect();
	}
	m_pCells = new vector<CCell*>(*pCells);
	vector<CTriggerBox*>::const_iterator iter = pTriggerBoxes->begin();
	_string strKey = m_Desc.szActiveEventName;
	for (; iter != pTriggerBoxes->end(); ++iter) {
		if (SUCCEEDED((*iter)->Register(strKey, [this](const _float4x4* pTriggerredWorldMatrix) { ParseToObject(pTriggerredWorldMatrix); }))) {
			return S_OK;
		}
	}
	assert(false); // Not_Implement_Event
	return E_FAIL;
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
HRESULT CMarker::CreateMonster(_fvector& vTranslation, vector<CCell*>* pCells, _int iCellIndex, _int iUnitDescribe)
{
	m_pCells = new vector<CCell*>(*pCells);
	m_Desc.iCellIndex = iCellIndex;
	m_Desc.iUnitCode = 2;
	m_Desc.iUnitDescribe = iUnitDescribe;
	m_Desc.vRotationDegree = { 0.f, 0.f, 0.f };
	m_Desc.vScale = { 1.f, 1.f, 1.f };
	XMStoreFloat3(&m_Desc.vTranslation, vTranslation);
	ParseToObject(nullptr);
	return S_OK;
}

HRESULT CMarker::ParseToObject(const _float4x4* pTriggerredWorldMatrix)
{
	HRESULT hr = E_FAIL;
	switch (m_Desc.iUnitCode)
	{
	case 0:
		hr = GenerateProps();
		break;
	case 1:
		hr = GeneratePlayer();
		break;
	case 2:
		hr = GenerateMonsters();
		break;
	case 3:
		hr = GeneratePortal();
		break;
	case 4:
		hr = GenerateCamera(pTriggerredWorldMatrix);
		break;
	default:
		break;
	}
	return hr;
}

_bool CMarker::Compare_UnitCode(_int iCode)
{
	return m_Desc.iUnitCode == iCode;
}
_string CMarker::Get_ActiveEventName()
{
	return m_Desc.szActiveEventName;
}
HRESULT  CMarker::GenerateMonsters()
{
	switch (MONSTER_DESC(m_Desc.iUnitDescribe))
	{
	case MONSTER_DESC::SKELECTON:
		{
			CSkeleton* pMonster = { nullptr };
			CMarker::MARKER_PARSE_DESC MarkerDesc = {};
			MarkerDesc.vRotationRPYVector = { 0.f, m_pGameInstance->Random_Float(0.f, XM_2PI), 0.f };
			MarkerDesc.vScale = m_Desc.vScale;
			MarkerDesc.vTranslation = m_Desc.vTranslation;
			MarkerDesc.iCurrentCellIndex = m_Desc.iCellIndex;
			MarkerDesc.pCells = m_pCells; m_bParsed = true;
			if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CSkeleton>(g_iStaticLevel, NEXT_LEVEL, LAYER_MONSTER, &MarkerDesc, nullptr, (CGameObject**)(&pMonster)))) {
				return E_FAIL;
			}
		} break;
	case MONSTER_DESC::ZOMBIE:
		{
			CZombie* pMonster = { nullptr };
			CMarker::MARKER_PARSE_DESC MarkerDesc = {};
			MarkerDesc.vRotationRPYVector = { 0.f, m_pGameInstance->Random_Float(0.f, XM_2PI), 0.f };
			MarkerDesc.vScale = m_Desc.vScale;
			MarkerDesc.vTranslation = m_Desc.vTranslation;
			MarkerDesc.iCurrentCellIndex = m_Desc.iCellIndex;
			MarkerDesc.pCells = m_pCells; m_bParsed = true;
			if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CZombie>(g_iStaticLevel, NEXT_LEVEL, LAYER_MONSTER, &MarkerDesc, nullptr, (CGameObject**)(&pMonster)))) {
				return E_FAIL;
			}
		} break;
	case MONSTER_DESC::VALTAN:
		{
			CValtan* pMonster = { nullptr };
			CMarker::MARKER_PARSE_DESC MarkerDesc = {};
			MarkerDesc.vRotationRPYVector = m_Desc.vRotationDegree;
			MarkerDesc.vScale = m_Desc.vScale;
			MarkerDesc.vTranslation = m_Desc.vTranslation;
			MarkerDesc.iCurrentCellIndex = m_Desc.iCellIndex;
			MarkerDesc.pCells = m_pCells; m_bParsed = true;
			if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CValtan>(g_iStaticLevel, NEXT_LEVEL, LAYER_MONSTER, &MarkerDesc, nullptr, (CGameObject**)(&pMonster)))) {
				return E_FAIL;
			}
		} break;
	case MONSTER_DESC::MOBSPAWNER:
		{
			CMobSpawner* pMonster = { nullptr };
			CMarker::MARKER_PARSE_DESC MarkerDesc = {};
			MarkerDesc.vRotationRPYVector = m_Desc.vRotationDegree;
			MarkerDesc.vScale = m_Desc.vScale;
			MarkerDesc.vTranslation = m_Desc.vTranslation;
			MarkerDesc.iCurrentCellIndex = m_Desc.iCellIndex;
			MarkerDesc.pCells = m_pCells; m_bParsed = true;
			if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CMobSpawner>(g_iStaticLevel, NEXT_LEVEL, LAYER_MONSTER, &MarkerDesc, nullptr, (CGameObject**)(&pMonster)))) {
				return E_FAIL;
			}
		}  break;
	case MONSTER_DESC::REDSTONEMONSTROSITY:
		{

		} break;
	default:
		break;
	}
	return S_OK;
}
HRESULT  CMarker::GenerateProps()
{
	switch (m_Desc.iUnitDescribe)
	{
	case 0:
	{
		LIGHT_DESC LightDesc = {};
		LightDesc.eType = LIGHT::POINT;
		LightDesc.fRange = 10.f;
		LightDesc.vDiffuse = { 0.8f, 0.4f, 0.2f, 0.f };
		LightDesc.vAmbient = { 1.f, 1.f, 1.f, 0.f };
		LightDesc.vSpecular = { 0.5f, 0.25f, 0.08f, 0.f };
		LightDesc.vPosition = { m_Desc.vTranslation.x, m_Desc.vTranslation.y, m_Desc.vTranslation.z, 1.f };
		LightDesc.fRange = 5.f;/* 6.f;*/
		_string strLightName = m_Desc.szActiveEventName;
		size_t iUnderscorePos = strLightName.find_last_of('_');
		if (iUnderscorePos == string::npos) {
			return E_FAIL;
		}
		_string strLightIndex = strLightName.substr(iUnderscorePos + 1);
		if (FAILED(m_pGameInstance->On_Light(NEXT_LEVEL, TEXT("LOCAL_LIGHT_") + CMyTools::ToWstring(strLightIndex), LightDesc, nullptr))) {
			return E_FAIL;
		}
	} break;
	case 1:
	{
		_string strLightName = m_Desc.szActiveEventName;
		size_t iUnderscorePos = strLightName.find_last_of('_');
		if (iUnderscorePos == string::npos) {
			return E_FAIL;
		}
		_string strLightIndex = strLightName.substr(iUnderscorePos + 1);
		if (FAILED(m_pGameInstance->Off_Light(CURRENT_LEVEL, TEXT("LOCAL_LIGHT_") + CMyTools::ToWstring(strLightIndex)))) {
			return E_FAIL;
		}
	} break;
	case 2:
	{
		LIGHT_DESC LightDesc = {};
		LightDesc.eType = LIGHT::POINT;
		LightDesc.fRange = 10.f;
		LightDesc.vDiffuse = CMyTools::ColorRGBA_HEXtoFLOAT4(0x11683dff);
		LightDesc.vAmbient = { 1.f, 1.f, 1.f, 0.f };
		LightDesc.vSpecular = { 0.f, 0.f, 0.f, 0.f };
		LightDesc.vPosition = { m_Desc.vTranslation.x, m_Desc.vTranslation.y, m_Desc.vTranslation.z, 1.f };
		LightDesc.fRange = 10.f;
		_string strLightName = m_Desc.szActiveEventName;
		size_t iUnderscorePos = strLightName.find_last_of('_');
		if (iUnderscorePos == string::npos) {
			return E_FAIL;
		}
		_string strLightIndex = strLightName.substr(iUnderscorePos + 1);
		if (FAILED(m_pGameInstance->On_Light(NEXT_LEVEL, TEXT("Final_Torch_Light") + CMyTools::ToWstring(strLightIndex), LightDesc, nullptr))) {
			return E_FAIL;
		}

		CGameObject* pFirePillar = nullptr;
		m_pGameInstance->Add_GameObject_ToLayer<CFirePillar>(g_iStaticLevel, NEXT_LEVEL, LAYER_PROP, nullptr, nullptr, &pFirePillar);
		CTransform* pTransform = pFirePillar->Find_Component<CTransform>("Main_CTransform");
		pTransform->Set_State(STATE::POSITION, XMLoadFloat4(&LightDesc.vPosition));
	} break;
	default:
		break;
	}
	return S_OK;
}
HRESULT  CMarker::GeneratePlayer()
{
	CPlayer::PLAYER_DESC Desc = {};
	Desc.iCurrentCellIndex = m_Desc.iCellIndex;
	Desc.pCells = m_pCells; m_bParsed = true;
	Desc.vScale = m_Desc.vScale;
	Desc.vRotationDegree = m_Desc.vRotationDegree;
	Desc.vTranslation = m_Desc.vTranslation;
	CPlayer* pPlayer = { nullptr };
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CPlayer>(g_iStaticLevel, NEXT_LEVEL, LAYER_PLAYER, &Desc, nullptr, (CGameObject**)(&pPlayer)))) {
		return E_FAIL;
	}
	CInfoInstance::GetInstance()->Set_RestartPosition(m_Desc.szActiveEventName, (LEVEL)NEXT_LEVEL);
	return S_OK;
}
HRESULT CMarker::GeneratePortal()
{
	switch (m_Desc.iUnitDescribe)
	{
	case 0:
	{
		CPortal* pPortal = { nullptr };
		CMarker::MARKER_PARSE_DESC MarkerDesc = {};
		MarkerDesc.vRotationRPYVector = m_Desc.vRotationDegree;
		MarkerDesc.vScale = m_Desc.vScale;
		MarkerDesc.vTranslation = m_Desc.vTranslation;
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CPortal>(g_iStaticLevel, NEXT_LEVEL, LAYER_PORTAL, &MarkerDesc, nullptr, (CGameObject**)(&pPortal)))) {
			return E_FAIL;
		}
	}
		break;
	case 1:
	{
		if (CInfoInstance::GetInstance()->IsRestartable()) {
			if (nullptr == m_pGameInstance->Get_Layer(CURRENT_LEVEL, LAYER_PLAYER)) {
				GeneratePlayer();
				_uint iSound = SOUND::SD_KIND::PLAYER_RESPAWN00 + m_pGameInstance->Random_Int(0, 3);
				m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::EFFECT, false, false);
			}
		}
		CInfoInstance::GetInstance()->Set_RestartPosition(m_Desc.szActiveEventName, (LEVEL)NEXT_LEVEL);
		_uint iSound = SOUND::SD_KIND::PLAYER_HEARTBEAT00;
		m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::EFFECT, false, false);

	}
		break;
	default:
		break;
	}
	return S_OK;
}
HRESULT  CMarker::GenerateCamera(const _float4x4* pTriggerredWorldMatrix)
{
	switch (m_Desc.iUnitDescribe)
	{
	case 0:
	{
		CFixedCamera_Container::FIXEDCAMERACONTAINER_DESC Desc = {};
		Desc.pColliderRegion = pTriggerredWorldMatrix;
		_fmatrix matFixed = XMMatrixAffineTransformation(XMLoadFloat3(&m_Desc.vScale), XMVectorZero(),
			XMQuaternionRotationRollPitchYawFromVector(XMLoadFloat3(&m_Desc.vRotationDegree)), XMLoadFloat3(&m_Desc.vTranslation));
		_float4x4 matFixedWorld = {};
		XMStoreFloat4x4(&matFixedWorld, matFixed);
		Desc.pFixedPosition = &matFixedWorld;
		_string strEventName = m_Desc.szActiveEventName;
		Desc.pEventName = &strEventName;
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CFixedCamera_Container>(g_iStaticLevel, NEXT_LEVEL, LAYER_REGION, &Desc, nullptr))) {
			return E_FAIL;
		}
	}
		break;
	case 1:
		break;
	default:
		break;
	}

	return S_OK;
}
void CMarker::Create_Effect()
{
	CEffectGroup::EFFECTGROUP_DESC Desc = {};
	Desc.vScale = { 1.f, 1.f, 1.f };
	Desc.vEulerRadian = { XMConvertToRadians(m_Desc.vRotationDegree.x), XMConvertToRadians(m_Desc.vRotationDegree.y), XMConvertToRadians(m_Desc.vRotationDegree.z) };
	Desc.vTranslation = m_Desc.vTranslation;
	Desc.vTranslation.y += 0.01f;
	Desc.fMaximumLifeTime = Desc.fAnimDuration = FLT_MAX;
	Desc.fPlaySpeed = 1.f;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_ReviveZone>(g_iStaticLevel, NEXT_LEVEL, LAYER_EFFECT, &Desc, nullptr, &m_pBindedObject))) {
		assert(false);
	}
	SAFE_ADDREF(m_pBindedObject);
}
void CMarker::Free()
{
	__super::Free();
	if (false == m_bParsed) {
		Safe_Delete(m_pCells);
	}
	SAFE_RELEASE(m_pGameInstance);
	if (nullptr != m_pBindedObject) {
		m_pBindedObject->Set_Dead();
		SAFE_RELEASE(m_pBindedObject);
	}
}
