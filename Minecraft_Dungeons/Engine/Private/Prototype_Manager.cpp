#include "pch.h"
#include "Prototype_Manager.h"
#include "GameInstance.h"

CPrototype_Manager::CPrototype_Manager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: m_pDevice(pDevice),
	m_pContext(pContext),
	m_pGameInstance { CGameInstance::GetInstance() }
{
	SAFE_ADDREF(m_pDevice);
	SAFE_ADDREF(m_pContext);
	SAFE_ADDREF(m_pGameInstance);
}

HRESULT CPrototype_Manager::Initialize(_uint iNumLevels)
{
	m_iLevelNumber = iNumLevels;

	m_pPrototypes = new map<size_t, CBase*>[iNumLevels];

	if (FAILED(Ready_StaticComponents())) {
		return E_FAIL;
	}
	if (FAILED(Ready_EngineAssets())) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CPrototype_Manager::Clear_Resource(_uint _iLevelindex)
{
	for (auto& Pair : m_pPrototypes[_iLevelindex]) {
		SAFE_RELEASE(Pair.second);
	}

	m_pPrototypes[_iLevelindex].clear();
	return S_OK;
}

HRESULT CPrototype_Manager::Ready_StaticComponents()
{
	if (FAILED(Add_Prototype<CTransform>(g_iStaticLevel, CTransform::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}

	if (FAILED(Add_Prototype<CTexture>(g_iStaticLevel, CTexture::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}

	if (FAILED(Add_Prototype<CVIBuffer_Rect>(g_iStaticLevel, CVIBuffer_Rect::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(Add_Prototype<CVIBuffer_Cube>(g_iStaticLevel, CVIBuffer_Cube::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(Add_Prototype<CShader>(g_iStaticLevel, CShader::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(Add_Prototype<CUIButton>(g_iStaticLevel, CUIButton::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(Add_Prototype<CUIProgressBar>(g_iStaticLevel, CUIProgressBar::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(Add_Prototype<CModel>(g_iStaticLevel, CModel::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(Add_Prototype<CModel_Capture>(g_iStaticLevel, CModel_Capture::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(Add_Prototype<CVIBuffer_ChunkTerrain>(g_iStaticLevel, CVIBuffer_ChunkTerrain::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(Add_Prototype<CVIBuffer_CellDot>(g_iStaticLevel, CVIBuffer_CellDot::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(Add_Prototype<CVIBuffer_Instance_Point>(g_iStaticLevel, CVIBuffer_Instance_Point::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(Add_Prototype<CNavigation>(g_iStaticLevel, CNavigation::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(Add_Prototype<CCollider>(g_iStaticLevel, CCollider::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(Add_Prototype<CTrail>(g_iStaticLevel, CTrail::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CPrototype_Manager::Ready_EngineAssets()
{
	if (FAILED(m_pGameInstance->Load_Shader_Effects(TEXT("../Bin/Resources/ShaderFiles/Shader_VtxPosTex.hlsl"),
		TEXT("FX_POSTEX"), VTXPOSTEX::Elements, VTXPOSTEX::iNumElements))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Shader_Effects(TEXT("../Bin/Resources/ShaderFiles/Shader_Deferred.hlsl"),
		TEXT("FX_DEFERRED"), VTXPOSTEX::Elements, VTXPOSTEX::iNumElements))) {
		return E_FAIL;
	}
	return S_OK;
}

CPrototype_Manager* CPrototype_Manager::Create(_uint iNumLevels, ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CPrototype_Manager* pInstance = new CPrototype_Manager(pDevice, pContext);

	if (FAILED(pInstance->Initialize(iNumLevels)))
	{
		MSG_BOX("Failed to Created : CPrototype_Manager");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CPrototype_Manager::Free()
{
	__super::Free();

	for (size_t i = 0; i < m_iLevelNumber; i++)
	{
		for (auto& Pair : m_pPrototypes[i]) {
			SAFE_RELEASE(Pair.second);
		}
		m_pPrototypes[i].clear();
	}
	Safe_Delete_Array(m_pPrototypes);

	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);
	SAFE_RELEASE(m_pGameInstance);
}
