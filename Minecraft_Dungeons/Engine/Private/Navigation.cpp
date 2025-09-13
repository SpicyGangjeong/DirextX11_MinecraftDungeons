#include "pch.h"
#include "Navigation.h"

#include "Cell.h"
#include "Shader.h"
#include "GameInstance.h"

_float4x4 CNavigation::s_WorldMatrix = { };

CNavigation::CNavigation(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CComponent{ pDevice, pContext }
{

}

CNavigation::CNavigation(const CNavigation& rhs)
	: CComponent(rhs)
{
}

HRESULT CNavigation::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CNavigation::Initialize(void* pArg)
{
	if (nullptr == pArg){
		return S_OK;
	}

#ifdef _DEBUG
	m_pShader = m_pGameInstance->Clone_Prototype<CShader>(g_iStaticLevel, m_pGameInstance->Find_Effects(TEXT("FX_CELL")));
	if (nullptr == m_pShader){
		return E_FAIL;
	}
#endif

	NAVIGATION_DESC* pDesc = static_cast<NAVIGATION_DESC*>(pArg);

	m_iCurrentCellIndex = pDesc->iCurrentCellIndex;
	m_pCells = pDesc->pCells;

	for (auto pCell : *m_pCells){
		SAFE_ADDREF(pCell);
	}

	return S_OK;
}

void CNavigation::Update(_fmatrix WorldMatrix) {
		XMStoreFloat4x4(&s_WorldMatrix, WorldMatrix);
}

_bool CNavigation::isMove(_fvector vPosition)
{
	_vector		vLocalPos = XMVector3TransformCoord(vPosition, XMMatrixInverse(nullptr, XMLoadFloat4x4(&s_WorldMatrix)));

	_int		iNeighborIndex = { -1 };

	_bool		isIn = (*m_pCells)[m_iCurrentCellIndex]->isIn(vLocalPos, &iNeighborIndex);

	if (true == isIn)
	{
		return true;
	}
	else
	{
		/* 나간 방향에 이웃이 있냐? */
		if (-1 != iNeighborIndex)
		{
			m_iCurrentCellIndex = iNeighborIndex;
			return true;
		}
		else{
			return false;
		}
	}
}

void CNavigation::Compute_Height(CTransform* pTransform)
{
	_vector		vLocalPos = XMVector3TransformCoord(pTransform->Get_State(STATE::POSITION), XMMatrixInverse(nullptr, XMLoadFloat4x4(&s_WorldMatrix)));


	_float		fHeight = (*m_pCells)[m_iCurrentCellIndex]->Compute_Height(vLocalPos);

	vLocalPos = XMVectorSetY(vLocalPos, fHeight);


	pTransform->Set_State(STATE::POSITION, XMVector3TransformCoord(vLocalPos, XMLoadFloat4x4(&s_WorldMatrix)));
}

#ifdef _DEBUG

void CNavigation::Change_PrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY eType)
{
	if (-1 != m_iCurrentCellIndex)
	{
		return;
	}

	for (auto pCell : *m_pCells) {
		pCell->Change_PrimitiveTopology(eType);
	}
}

HRESULT CNavigation::Render()
{
	if (nullptr == m_pCells) {
		return E_FAIL;
	}
	if (FAILED(m_pShader->Bind_Matrix("g_matView", m_pGameInstance->Get_Transform_Float4x4(D3DTS::VIEW)))){
		return E_FAIL;
	}
	if (FAILED(m_pShader->Bind_Matrix("g_matProj", m_pGameInstance->Get_Transform_Float4x4(D3DTS::PROJ)))){
		return E_FAIL;
	}

	_float4		vColor = { };
	_float4x4	WorldMatrix = s_WorldMatrix;
	{
		if (-1 != m_iCurrentCellIndex) {
			WorldMatrix._42 += 0.25f;
			vColor = _float4(1.f, 0.f, 0.f, 1.f);
		}
		else
		{
			WorldMatrix._42 += 0.15f;
			vColor = _float4(0.f, 1.f, 1.f, 1.f);
		}
	}

	if (FAILED(m_pShader->Bind_Matrix("g_matWorld", &WorldMatrix))){
		return E_FAIL;
	}

	if (FAILED(m_pShader->Bind_RawValue("g_vColor", &vColor, sizeof(_float4)))){
		return E_FAIL;
	}

	m_pShader->Begin(0);

	if (-1 != m_iCurrentCellIndex)
	{
		return (*m_pCells)[m_iCurrentCellIndex]->Render();
	}

	for (auto pCell :*m_pCells){
		pCell->Render();
	}

	return S_OK;
}
#endif

CNavigation* CNavigation::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CNavigation* pInstance = new CNavigation(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CNavigation");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}


CComponent* CNavigation::Clone(void* pArg, class CGameObject* pOwner)
{
	CNavigation* pInstance = new CNavigation(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CNavigation");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}


void CNavigation::Free()
{
	__super::Free();

#ifdef _DEBUG
	SAFE_RELEASE(m_pShader);
#endif
	if (true == m_bCloned) {
		for (CCell* pCell : *m_pCells) {
			SAFE_RELEASE(pCell);
		}
		m_pCells = nullptr; // 벡터포인터라서 clear를 부르면 안되고 nullptr 을 가리키게 해야함
	}
}

void CNavigation::Describe_Entity()
{
}
