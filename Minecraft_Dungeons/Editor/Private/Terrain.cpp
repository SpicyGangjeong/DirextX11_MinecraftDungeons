#include "pch.h"
#include "Terrain.h"
#include "Cell.h"
#include "GameInstance.h"


CTerrain::CTerrain(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CTerrain::CTerrain(const CTerrain& rhs)
	: CGameObject(rhs)
{
}

HRESULT CTerrain::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CTerrain::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))){
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))){
		return E_FAIL;
	}

	return S_OK;
}

void CTerrain::Priority_Update(_float fTimeDelta)
{

}

void CTerrain::Update(_float fTimeDelta)
{
	m_pNavigationCom->Update(XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));
}

void CTerrain::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::NONLIGHT, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CTerrain::Render()
{
	m_pNavigationCom->Render();
	return S_OK;
}

HRESULT CTerrain::IsPicked(_int& iHittedCellIndex, _float3& vHittedCellPos)
{
	_fmatrix matInversed = m_pTransformCom->Get_WorldMatrixInv();
	m_pGameInstance->Ray_WorldToLocal(&matInversed);
	for (int i = 0; i < m_pCells->size(); ++i) {
		if (true == (m_pGameInstance->MousePicking_InWorldSpace(*(*m_pCells)[i]->Get_ConstPoint(NAVI_POINT::A), *(*m_pCells)[i]->Get_ConstPoint(NAVI_POINT::B), *(*m_pCells)[i]->Get_ConstPoint(NAVI_POINT::C), vHittedCellPos))) {
			iHittedCellIndex = i;
			return S_OK;
		}
	}
	return E_FAIL;
}
void CTerrain::Change_PrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY eType) {
	m_pNavigationCom->Change_PrimitiveTopology(eType);
}
HRESULT CTerrain::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC DescTransform = {};
	DescTransform.fRadius = FLT_MAX;
	DescTransform.fRotationPerSec = 0.f;
	DescTransform.fSpeedPerSec = 0.f;
	if (FAILED(__super::Ready_Components(&DescTransform))) {
		return E_FAIL;
	}

	if (nullptr == pArg) {
		assert(false);
		return E_FAIL;
	}

	TERRAIN_DESC* pDesc = static_cast<TERRAIN_DESC*>(pArg);
	m_pCells = pDesc->pCells;
	CNavigation::NAVIGATION_DESC pDescNavigation = {};
	pDescNavigation.iCurrentCellIndex = -1;
	pDescNavigation.pCells = pDesc->pCells;
	pDescNavigation.bReleaseVectorSelf = false;
	if (FAILED(Add_Component<CNavigation>("Main_CNavigation", g_iStaticLevel, &m_pNavigationCom, &pDescNavigation))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CTerrain::Bind_ShaderResources()
{
	return S_OK;
}

CTerrain* CTerrain::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CTerrain* pInstance = new CTerrain(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CTerrain");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CTerrain::Clone(void* pArg, CGameObject* pOwner)
{
	CTerrain* pInstance = new CTerrain(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CTerrain");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CTerrain::Free()
{
	__super::Free();
	SAFE_RELEASE(m_pNavigationCom);
}

void CTerrain::Describe_Entity()
{
}
