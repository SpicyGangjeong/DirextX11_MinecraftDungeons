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

_bool CNavigation::isMove(_fvector vCurrentPos, _fvector vCurrentDir, _vector& vCorrectOut)
{
	_matrix		matLocal = XMMatrixInverse(nullptr, XMLoadFloat4x4(&s_WorldMatrix));
	_vector		vLocalCurrentPos = XMVector3TransformCoord(vCurrentPos, matLocal);
	_vector		vCurrentDirection = XMVector3TransformNormal(vCurrentDir, matLocal);
	_vector		vEstimatedDestination = vLocalCurrentPos + vCurrentDirection;

	_int   iOuts[3] = { -2, -2, -2 };
	CCell* pCell = (*m_pCells)[m_iCurrentCellIndex];

	if (pCell->isIn(vEstimatedDestination, iOuts))
	{
		vCorrectOut = vCurrentDir;
		return true;
	}

	_int blockedLine = -1; 
	_int blockedCnt = 0;
	_int iNeighborLines[3]; 
	_int iNeighborIndices[3]; 
	_int iNeighborCnt = 0;

	for (_int i = 0; i < 3; ++i)
	{
		_int iValue = iOuts[i];
		if (iValue == -2) {
			continue;
		}
		if (iValue == -1) {
			blockedLine = i; // i는 실제 셀의 인덱스 순서와 같음
			blockedCnt++;
		}
		else { 
			iNeighborLines[iNeighborCnt] = i; // 라인인덱스도 i랑 같음
			iNeighborIndices[iNeighborCnt] = iValue; // iValue는 해당방향에 있는 셀의 인덱스
			iNeighborCnt++;
		}
	}

	if (blockedCnt >= 2)
	{
		return false; // 이동취소
	}

	if (blockedCnt == 1 && iNeighborCnt == 0) // 슬라이딩인데 한쪽 면에 제대로 박은 슬라이딩, 두 선분을 동시에 지나치지 않은거
	{
		_vector vNeighborNormal = XMLoadFloat3(pCell->Get_Normarl((NAVI_LINE)blockedLine));
		vCorrectOut = vCurrentDir - XMVector3Dot(vCurrentDir, vNeighborNormal) * vNeighborNormal;
		return true;
	}

	if (iNeighborCnt > 0)
	{
		_float BestSimilar = -FLT_MAX;
		_int   BestSimilarIndex = 0;

		for (int iNeigborIndex = 0; iNeigborIndex < iNeighborCnt; ++iNeigborIndex)
		{
			XMVECTOR vDestNeighborNormal = XMLoadFloat3(pCell->Get_Normarl((NAVI_LINE)iNeighborLines[iNeigborIndex]));
			//XMVector3Dot(vCurrentDirection, vDestNeighborNormal) -> 해당 면이 내 현재 이동벡터랑 얼마나
			// 이동방향이 같은지를 나타냄
			// 그래서 이웃cnt가 여럿이면 그 이웃으로 향하는 노말벡터와 내 벡터를 비교해서 나가는 방향이 얼마나 일치하는지에 따라서
			// 즉, 어느 면에 제대로 박았는지에 따라서 그 방향의  인덱스로 내 현재 인덱스를 설정함
			_float vSimilarCalculated = XMVectorGetX(XMVector3Dot(vCurrentDirection, vDestNeighborNormal));
			if (vSimilarCalculated > BestSimilar) { // 내적이라서 방향이 같으면 같을수록 양수로 더 커짐
				BestSimilar = vSimilarCalculated;
				BestSimilarIndex = iNeigborIndex;
			}
		}

		m_iCurrentCellIndex = iNeighborIndices[BestSimilarIndex];
		vCorrectOut = vCurrentDir;
		return true;
	}
	assert(false);

	vCorrectOut = vCurrentDir;
	return true;
}
_bool CNavigation::Get_NearCell(_fvector vCurrentPos, _int& iDestCell)
{
	const XMMATRIX matWorld = XMLoadFloat4x4(&s_WorldMatrix);
	const XMMATRIX matInvWorld = XMMatrixInverse(nullptr, matWorld);
	XMVECTOR vLocalPos = XMVector3TransformCoord(vCurrentPos, matInvWorld);

	int outs[3] = { -2, -2, -2 };
	if ((*m_pCells)[m_iCurrentCellIndex]->isIn(vLocalPos, outs)) {
		iDestCell = m_iCurrentCellIndex;
		return true; // 여전히 현재 셀 안
	}

	// 밖이라면, 통과한 이웃을 하나 선택 (여러 개면 아무거나 우선)
	auto pick_next = [&](int iOuts[3])->int {
		for (int i = 0; i < 3; ++i) {
			if (iOuts[i] >= 0) {
				return iOuts[i];
			}
		}
		return -1; // 전부 막힘(-1) 또는 미통과(-2)
	};

	int next = pick_next(outs);
	if (next < 0) return false; // 전부 막힘

	// 큰 델타로 여러 셀을 연속 통과하는 경우 대비 (가드 한정)
	for (int guard = 0; guard < 8; ++guard) {
		int outs2[3] = { -2, -2, -2 };
		if ((*m_pCells)[next]->isIn(vLocalPos, outs2)) {
			iDestCell = next;
			return true;
		}
		int nn = pick_next(outs2);
		if (nn < 0) return false;
		next = nn;
	}
	return false; // 비정상적 상황
}

void CNavigation::Compute_Height(CTransform* pTransform, _float fTimeDelta, _bool bIsHover)
{
	_vector		vLocalPos = XMVector3TransformCoord(pTransform->Get_State(STATE::POSITION), XMMatrixInverse(nullptr, XMLoadFloat4x4(&s_WorldMatrix)));


	_float		fHeight = (*m_pCells)[m_iCurrentCellIndex]->Compute_Height(vLocalPos);
	_float		fAttitude = XMVectorGetY(vLocalPos);
	if (fAttitude <= fHeight) { // 기본적으로 땅보다 Y가 낮다면 
		vLocalPos = XMVectorSetY(vLocalPos, fHeight); // 땅 Y를 탐
	}
	// 땅보다 Y가 높으면
	else if (NOT(bIsHover)) { // 공중스킬 사용 중이 아니라면
		_float fEstimatedHeight = fAttitude - (GRAVITY * fTimeDelta);
		vLocalPos = XMVectorSetY(vLocalPos, max(fHeight, fEstimatedHeight)); // 중력가속도 영향을 받음
	}
	pTransform->Set_State(STATE::POSITION, XMVector3TransformCoord(vLocalPos, XMLoadFloat4x4(&s_WorldMatrix)));
}

const vector<class CCell*>* CNavigation::Get_CellPtr() const
{
	return m_pCells;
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
