#include "pch.h"
#include "Cell.h"

#include "VIBuffer_Cell.h"

CCell::CCell(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: m_pDevice{ pDevice }
	, m_pContext{ pContext }
{
	SAFE_ADDREF(m_pDevice);
	SAFE_ADDREF(m_pContext);
}

_vector CCell::Get_Point(NAVI_POINT ePoint)
{
	return XMLoadFloat3(&m_vPoints[ENUM_CLASS(ePoint)]);
}

const _float3* CCell::Get_ConstPoint(NAVI_POINT ePoint)
{
	return &m_vPoints[ENUM_CLASS(ePoint)];
}

const _float3* CCell::Get_Normarl(NAVI_LINE eLine)
{
	return &m_vNormals[ENUM_CLASS(eLine)];
}

void CCell::Set_Neighbor(NAVI_LINE eLine, CCell* pNeighbor) 
{
	m_NeighborIndices[ENUM_CLASS(eLine)] = pNeighbor->m_iIndex;
}

HRESULT CCell::Initialize(const _float3* pPoints, _uint iIndex)
{
	if (nullptr == pPoints) {
		return S_OK; // 로딩 전용
	}
	memcpy(m_vPoints, pPoints, sizeof(_float3) * ENUM_CLASS(NAVI_POINT::END));

	_float3			vLines[ENUM_CLASS(NAVI_LINE::END)] = {};

	XMStoreFloat3(&vLines[ENUM_CLASS(NAVI_LINE::AB)], XMVector3Normalize(XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::B)]) - XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::A)])));
	XMStoreFloat3(&vLines[ENUM_CLASS(NAVI_LINE::BC)], XMVector3Normalize(XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::C)]) - XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::B)])));
	XMStoreFloat3(&vLines[ENUM_CLASS(NAVI_LINE::CA)], XMVector3Normalize(XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::A)]) - XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::C)])));

	m_vNormals[ENUM_CLASS(NAVI_LINE::AB)] = _float3( vLines[ENUM_CLASS(NAVI_LINE::AB)].z * -1.f, 0.f, vLines[ENUM_CLASS(NAVI_LINE::AB)].x);
	m_vNormals[ENUM_CLASS(NAVI_LINE::BC)] = _float3( vLines[ENUM_CLASS(NAVI_LINE::BC)].z * -1.f, 0.f, vLines[ENUM_CLASS(NAVI_LINE::BC)].x);
	m_vNormals[ENUM_CLASS(NAVI_LINE::CA)] = _float3( vLines[ENUM_CLASS(NAVI_LINE::CA)].z * -1.f, 0.f, vLines[ENUM_CLASS(NAVI_LINE::CA)].x);

	m_iIndex = iIndex;

	m_pVIBuffer = CVIBuffer_Cell::Create(m_pDevice, m_pContext, pPoints);
	if (nullptr == m_pVIBuffer)
		return E_FAIL;

	XMStoreFloat4(&m_vPlane, XMPlaneFromPoints( XMLoadFloat3(&m_vPoints[0]), XMLoadFloat3(&m_vPoints[1]), XMLoadFloat3(&m_vPoints[2])));

	return S_OK;
}

_bool CCell::isIn(_fvector vLocalPos, _int* iOuts)
{
	_bool inside = true;
	for (int i = 0; i < 3; ++i)
	{
		_vector vToPosition = vLocalPos - XMLoadFloat3(&m_vPoints[i]);
		_vector vNormalLine = XMLoadFloat3(&m_vNormals[i]);

		if (XMVectorGetX(XMVector3Dot(vToPosition, vNormalLine)) > 0.f)
		{
			inside = false;
			iOuts[i] = m_NeighborIndices[i]; // -1=막힘
		}
		else
		{
			iOuts[i] = -2; // 이 라인은 적어도 지나가지 않음
		}
	}
	return inside; 
}

_bool CCell::Compare(_fvector vSourPoint, _fvector vDestPoint)
{
	if (true == XMVector3Equal(XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::A)]), vSourPoint))
	{
		if (true == XMVector3Equal(XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::B)]), vDestPoint))
			return true;

		if (true == XMVector3Equal(XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::C)]), vDestPoint))
			return true;
	}
	if (true == XMVector3Equal(XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::B)]), vSourPoint))
	{
		if (true == XMVector3Equal(XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::C)]), vDestPoint))
			return true;

		if (true == XMVector3Equal(XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::A)]), vDestPoint))
			return true;
	}

	if (true == XMVector3Equal(XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::C)]), vSourPoint))
	{
		if (true == XMVector3Equal(XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::A)]), vDestPoint))
			return true;

		if (true == XMVector3Equal(XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::B)]), vDestPoint))
			return true;
	}
	return false;
}

_float CCell::Compute_Height(_fvector vPoint)
{
	return (-m_vPlane.x * XMVectorGetX(vPoint) 
		- m_vPlane.z * XMVectorGetZ(vPoint) - m_vPlane.w) / m_vPlane.y;
}

HRESULT CCell::SaveAsBinary(HANDLE hFile, DWORD& dwByte)
{
	if (UINT_MAX == m_iIndex) {
		assert(false); // 초기화 되지 않은 정점 저장 시도
		return E_FAIL;
	}
	WriteFile(hFile, &m_iIndex, sizeof(_uint), &dwByte, nullptr);
	
	WriteFile(hFile, m_vPoints, sizeof(_float3) * ENUM_CLASS(NAVI_POINT::END), &dwByte, nullptr);
	WriteFile(hFile, m_vNormals, sizeof(_float3) * ENUM_CLASS(NAVI_LINE::END), &dwByte, nullptr);
	WriteFile(hFile, m_NeighborIndices, sizeof(_int) * ENUM_CLASS(NAVI_LINE::END), &dwByte, nullptr);
	WriteFile(hFile, &m_vPlane, sizeof(_float4), &dwByte, nullptr);
	return S_OK;
}

HRESULT CCell::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	if (!ReadFile(hFile, &m_iIndex, sizeof(_uint), &dwByte, nullptr)) {
		return E_FAIL;
	}
	if (!ReadFile(hFile, m_vPoints, sizeof(_float3) * ENUM_CLASS(NAVI_POINT::END), &dwByte, nullptr)) {
		return E_FAIL;
	}
	if (!ReadFile(hFile, m_vNormals, sizeof(_float3) * ENUM_CLASS(NAVI_LINE::END), &dwByte, nullptr)) {
		return E_FAIL;
	}
	if (!ReadFile(hFile, m_NeighborIndices, sizeof(_int) * ENUM_CLASS(NAVI_LINE::END), &dwByte, nullptr)) {
		return E_FAIL;
	}
	if (!ReadFile(hFile, &m_vPlane, sizeof(_float4), &dwByte, nullptr)) {
		return E_FAIL;
	}
	m_pVIBuffer = CVIBuffer_Cell::Create(m_pDevice, m_pContext, m_vPoints);
	return S_OK;
}

void CCell::ReallocatedCellIndex(_uint iIndex)
{
	m_iIndex = iIndex;
}

void CCell::Change_PrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY eType) {
	m_pVIBuffer->Change_PrimitiveTopology(eType);
}
HRESULT CCell::Render()
{
	if (nullptr != m_pVIBuffer) {
		m_pVIBuffer->Bind_Resources();

		m_pVIBuffer->Render();
	}

	return S_OK;
}

CCell* CCell::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _float3* vPoints, _uint iIndex)
{
	CCell* pInstance = new CCell(pDevice, pContext);

	if (FAILED(pInstance->Initialize(vPoints, iIndex)))
	{
		MSG_BOX("Failed to Created : CCell");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CCell::Free()
{
	__super::Free();



#ifdef _DEBUG
	SAFE_RELEASE(m_pVIBuffer);
#endif

	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);
}
