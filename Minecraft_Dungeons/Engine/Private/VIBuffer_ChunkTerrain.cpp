#include "pch.h"
#include "VIBuffer_ChunkTerrain.h"
#include "GameInstance.h"

CVIBuffer_ChunkTerrain::CVIBuffer_ChunkTerrain(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CVIBuffer(pDevice, pContext)
{
}

CVIBuffer_ChunkTerrain::CVIBuffer_ChunkTerrain(const CVIBuffer_ChunkTerrain& rhs)
	:CVIBuffer(rhs)
{
}

HRESULT CVIBuffer_ChunkTerrain::SaveAsBinary(HANDLE hFile, DWORD& dwByte)
{
	DWORD iSize = (DWORD)m_targetValue.size();
 	WriteFile(hFile, &iSize, sizeof(DWORD), &dwByte, nullptr);
	WriteFile(hFile, m_targetValue.data(), iSize, &dwByte, nullptr);
	WriteFile(hFile, &m_iNumVerticesX, sizeof(_uint), &dwByte, nullptr);
	WriteFile(hFile, &m_iNumVerticesY, sizeof(_uint), &dwByte, nullptr);
	WriteFile(hFile, &m_iNumVerticesZ, sizeof(_uint), &dwByte, nullptr);
	return S_OK;
}
DWORD CVIBuffer_ChunkTerrain::Get_ByteSize()
{
	return (sizeof(DWORD) + (DWORD)(m_targetValue.size()) + sizeof(_uint) * 3);
}
HRESULT CVIBuffer_ChunkTerrain::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	return S_OK;
}

HRESULT CVIBuffer_ChunkTerrain::Picking_list(_matrix* pWorldMatrix, list<_float3>& vOut)
{
	/* 마우스 정보를 지형의 로컬로 변환시킨다. */
	_fmatrix InverseWorldMatrix = XMMatrixInverse(nullptr, *pWorldMatrix);
	m_pGameInstance->Ray_WorldToLocal(&InverseWorldMatrix);

	_uint	iNumIndices = {};

	for (_uint i = 0; i < m_iNumVerticesZ - 1; i++)
	{
		for (_uint j = 0; j < m_iNumVerticesX - 1; j++)
		{
			_float3 vPosition = {};
			_uint	iIndex = i * m_iNumVerticesX + j;

			_uint	iIndices[4] = {
				iIndex + m_iNumVerticesX,
				iIndex + m_iNumVerticesX + 1,
				iIndex + 1,
				iIndex
			};

			if (true == m_pGameInstance->MousePicking_InLocalSpace(m_pVertexPositions[iIndices[0]], m_pVertexPositions[iIndices[1]], m_pVertexPositions[iIndices[2]], vPosition))
			{
				XMStoreFloat3(&vPosition, XMVector3TransformCoord(XMLoadFloat3(&vPosition), *pWorldMatrix));
				vOut.push_back(vPosition);
			}

			if (true == m_pGameInstance->MousePicking_InLocalSpace(m_pVertexPositions[iIndices[0]], m_pVertexPositions[iIndices[2]], m_pVertexPositions[iIndices[3]], vPosition))
			{
				XMStoreFloat3(&vPosition, XMVector3TransformCoord(XMLoadFloat3(&vPosition), *pWorldMatrix));
				vOut.push_back(vPosition);
			}
		}
	}
	if (true == vOut.empty()) {
		return E_FAIL;;
	}
	return S_OK;
}

HRESULT CVIBuffer_ChunkTerrain::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CVIBuffer_ChunkTerrain::Initialize(void* pArg)
{
	if (pArg == nullptr) {
		return S_OK;
	}
	VIBuffer_ChunkTerrain_Desc* pDesc = static_cast<VIBuffer_ChunkTerrain_Desc*>(pArg);

	m_targetValue = pDesc->byteValues;
	m_targetValue.shrink_to_fit();

	m_iNumVerticesX = pDesc->iNumVerticesX;
	m_iNumVerticesY = pDesc->iNumVerticesY;
	m_iNumVerticesZ = pDesc->iNumVerticesZ;
	_float3 vHalfSize = { (_float)(m_iNumVerticesX >> 1), (_float)(m_iNumVerticesY >> 1), (_float)(m_iNumVerticesZ >> 1) };
	m_iNumVertices = m_iNumVerticesX * m_iNumVerticesZ;

	m_iNumVertexBuffers = 1;

	m_iVertexStride = sizeof(VTXNORTEX);

	m_iNumIndices = (m_iNumVerticesX - 1) * (m_iNumVerticesZ - 1) * 2 * 3;
	m_iIndexStride = sizeof(_uint);

	m_eIndexFormat = DXGI_FORMAT_R32_UINT;
	m_ePrimitive = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;

#pragma region VERTEX_BUFFER
	D3D11_BUFFER_DESC		VBDesc{};
	VBDesc.ByteWidth = m_iVertexStride * m_iNumVertices;
	VBDesc.Usage = D3D11_USAGE_DEFAULT;
	VBDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	VBDesc.StructureByteStride = m_iVertexStride;
	VBDesc.CPUAccessFlags = 0;
	VBDesc.MiscFlags = 0;

	VTXNORTEX* pVertices = new VTXNORTEX[m_iNumVertices];
	ZeroMemory(pVertices, sizeof(VTXNORTEX) * m_iNumVertices);

	m_pVertexPositions = new _float3[m_iNumVertices];
	ZeroMemory(m_pVertexPositions, sizeof(_float3) * m_iNumVertices);

	for (_uint i = 0; i < m_iNumVerticesZ; i++)
	{
		for (_uint j = 0; j < m_iNumVerticesX; j++)
		{
			_uint		iIndex = i * m_iNumVerticesX + j;

			m_pVertexPositions[iIndex] = pVertices[iIndex].vPosition = _float3(
				(_float)j - vHalfSize.x,
				(_float)(pDesc->byteValues[iIndex] & 0xff) - vHalfSize.y,
				(_float)i - vHalfSize.z );
			pVertices[iIndex].vNormal = _float3(0.f, 0.f, 0.f);
			pVertices[iIndex].vTexcoord = _float2(j / (m_iNumVerticesX - 1.f), i / (m_iNumVerticesZ - 1.f));
		}
	}

	D3D11_SUBRESOURCE_DATA	InitialVBData{};
	InitialVBData.pSysMem = pVertices;
#pragma endregion

#pragma region INDEX_BUFFER
	D3D11_BUFFER_DESC		IBDesc{};
	IBDesc.ByteWidth = m_iIndexStride * m_iNumIndices;
	IBDesc.Usage = D3D11_USAGE_DEFAULT;
	IBDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	IBDesc.StructureByteStride = m_iIndexStride;
	IBDesc.CPUAccessFlags = 0;
	IBDesc.MiscFlags = 0;


	_uint* pIndices = new _uint[m_iNumIndices];
	ZeroMemory(pIndices, sizeof(_uint) * m_iNumIndices);

	_uint		iNumIndices = {};

	for (_uint i = 0; i < m_iNumVerticesZ - 1; i++)
	{
		for (_uint j = 0; j < m_iNumVerticesX - 1; j++)
		{
			_uint		iIndex = i * m_iNumVerticesX + j;

			_uint		iIndices[4] = {
				iIndex + m_iNumVerticesX,
				iIndex + m_iNumVerticesX + 1,
				iIndex + 1,
				iIndex
			};

			_vector		vSourDir, vDestDir, vNormal;

			pIndices[iNumIndices++] = iIndices[0];
			pIndices[iNumIndices++] = iIndices[1];
			pIndices[iNumIndices++] = iIndices[2];

			vSourDir = XMLoadFloat3(&pVertices[iIndices[1]].vPosition) - XMLoadFloat3(&pVertices[iIndices[0]].vPosition);
			vDestDir = XMLoadFloat3(&pVertices[iIndices[2]].vPosition) - XMLoadFloat3(&pVertices[iIndices[1]].vPosition);
			vNormal = XMVector3Normalize(XMVector3Cross(vSourDir, vDestDir));

			XMStoreFloat3(&pVertices[iIndices[0]].vNormal, XMLoadFloat3(&pVertices[iIndices[0]].vNormal) + vNormal);
			XMStoreFloat3(&pVertices[iIndices[1]].vNormal, XMLoadFloat3(&pVertices[iIndices[1]].vNormal) + vNormal);
			XMStoreFloat3(&pVertices[iIndices[2]].vNormal, XMLoadFloat3(&pVertices[iIndices[2]].vNormal) + vNormal);

			pIndices[iNumIndices++] = iIndices[0];
			pIndices[iNumIndices++] = iIndices[2];
			pIndices[iNumIndices++] = iIndices[3];

			vSourDir = XMLoadFloat3(&pVertices[iIndices[2]].vPosition) - XMLoadFloat3(&pVertices[iIndices[0]].vPosition);
			vDestDir = XMLoadFloat3(&pVertices[iIndices[3]].vPosition) - XMLoadFloat3(&pVertices[iIndices[2]].vPosition);
			vNormal = XMVector3Normalize(XMVector3Cross(vSourDir, vDestDir));

			XMStoreFloat3(&pVertices[iIndices[0]].vNormal, XMLoadFloat3(&pVertices[iIndices[0]].vNormal) + vNormal);
			XMStoreFloat3(&pVertices[iIndices[2]].vNormal, XMLoadFloat3(&pVertices[iIndices[2]].vNormal) + vNormal);
			XMStoreFloat3(&pVertices[iIndices[3]].vNormal, XMLoadFloat3(&pVertices[iIndices[3]].vNormal) + vNormal);
		}
	}

	for (size_t i = 0; i < m_iNumVertices; i++)
	{
		XMStoreFloat3(&pVertices[i].vNormal,
			XMVector3Normalize(XMLoadFloat3(&pVertices[i].vNormal)));
	}

	D3D11_SUBRESOURCE_DATA	InitialIBData{};
	InitialIBData.pSysMem = pIndices;
#pragma endregion

	if (FAILED(m_pDevice->CreateBuffer(&VBDesc, &InitialVBData, &m_pVB)))
		return E_FAIL;

	if (FAILED(m_pDevice->CreateBuffer(&IBDesc, &InitialIBData, &m_pIB)))
		return E_FAIL;

	Safe_Delete_Array(pVertices);
	Safe_Delete_Array(pIndices);

	return S_OK;
}

CVIBuffer_ChunkTerrain* CVIBuffer_ChunkTerrain::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CVIBuffer_ChunkTerrain* pInstance = new CVIBuffer_ChunkTerrain(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CVIBuffer_ChunkTerrain");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CComponent* CVIBuffer_ChunkTerrain::Clone(void* pArg, class CGameObject* pOwner)
{
	CVIBuffer_ChunkTerrain* pInstance = new CVIBuffer_ChunkTerrain(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CVIBuffer_ChunkTerrain");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CVIBuffer_ChunkTerrain::Free()
{
	__super::Free();

	if (false != m_bCloned) {
		Safe_Delete_Array(m_pVertexPositions);
	}

}

void CVIBuffer_ChunkTerrain::Describe_Entity()
{
}
