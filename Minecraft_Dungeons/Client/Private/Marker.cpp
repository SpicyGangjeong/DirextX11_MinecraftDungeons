#include "pch.h"
#include "Marker.h"

CMarker::CMarker()
	:CBase()
{
}

CMarker* CMarker::Create()
{
	return  new CMarker();
}

HRESULT CMarker::ParseToObject()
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
		hr = GenerateCamera();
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
HRESULT  CMarker::GenerateMonsters()
{
	return S_OK;
}
HRESULT  CMarker::GenerateProps()
{
	return S_OK;
}
HRESULT  CMarker::GeneratePlayer()
{
	return S_OK;
}
HRESULT  CMarker::GenerateCamera()
{
	return S_OK;
}
void CMarker::Free()
{
	__super::Free();
}
