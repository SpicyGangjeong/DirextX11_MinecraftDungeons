#include "pch.h"
#include "Terrain.h"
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
#ifdef _DEBUG
	//if (m_pGameInstance->Key_Down(DIK_MINUS)) {
	//	m_pNavigationCom->Change_PrimitiveTopology(D3D10_PRIMITIVE_TOPOLOGY_LINESTRIP);
	//}
	//if (m_pGameInstance->Key_Down(DIK_EQUALS)) {
	//	m_pNavigationCom->Change_PrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	//}
#endif // _DEBUG

	m_pNavigationCom->Update(XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()));
}

void CTerrain::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::NONLIGHT, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CTerrain::Render()
{
#ifdef _DEBUG
	//m_pNavigationCom->Render();
#endif
	return S_OK;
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
	m_pCells = *pDesc->pCells;
	CNavigation::NAVIGATION_DESC pDescNavigation = {};
	pDescNavigation.iCurrentCellIndex = -1;
	pDescNavigation.pCells = new vector<CCell*>(*pDesc->pCells);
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
