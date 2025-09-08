#include "pch.h"
#include "Cell.h"

CCell::CCell()
{
}

HRESULT CCell::Initialize(const _float3* vPoints, _uint iIndex)
{
	memcpy(m_vPoints, vPoints, sizeof(_float3) * ENUM_CLASS(NAVI_POINT::END));

	_float3			vLines[ENUM_CLASS(NAVI_LINE::END)] = {};

	XMStoreFloat3(&vLines[ENUM_CLASS(NAVI_LINE::AB)],
		XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::B)]) - XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::A)]));
	XMStoreFloat3(&vLines[ENUM_CLASS(NAVI_LINE::BC)],
		XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::C)]) - XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::B)]));
	XMStoreFloat3(&vLines[ENUM_CLASS(NAVI_LINE::CA)],
		XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::A)]) - XMLoadFloat3(&m_vPoints[ENUM_CLASS(NAVI_POINT::C)]));

	m_vNormals[ENUM_CLASS(NAVI_LINE::AB)] = _float3(
		vLines[ENUM_CLASS(NAVI_LINE::AB)].z * -1.f, 0.f, vLines[ENUM_CLASS(NAVI_LINE::AB)].x);
	m_vNormals[ENUM_CLASS(NAVI_LINE::BC)] = _float3(
		vLines[ENUM_CLASS(NAVI_LINE::BC)].z * -1.f, 0.f, vLines[ENUM_CLASS(NAVI_LINE::BC)].x);
	m_vNormals[ENUM_CLASS(NAVI_LINE::CA)] = _float3(
		vLines[ENUM_CLASS(NAVI_LINE::CA)].z * -1.f, 0.f, vLines[ENUM_CLASS(NAVI_LINE::CA)].x);

	m_iIndex = iIndex;

	return S_OK;
}

CCell* CCell::Create(const _float3* vPoints, _uint iIndex)
{
	CCell* pInstance = new CCell();

	if (FAILED(pInstance->Initialize(vPoints, iIndex)))
	{
		MSG_BOX("Failed to Created : CCell");
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CCell::Free()
{
	__super::Free();
}
