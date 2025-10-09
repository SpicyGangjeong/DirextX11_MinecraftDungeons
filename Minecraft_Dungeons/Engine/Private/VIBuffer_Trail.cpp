#include "pch.h"
#include "VIBuffer_Trail.h"

CVIBuffer_Trail::CVIBuffer_Trail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CVIBuffer(pDevice, pContext)
{
}

CVIBuffer_Trail::CVIBuffer_Trail(const CVIBuffer_Trail& rhs)
	: CVIBuffer(rhs)
{
}

void CVIBuffer_Trail::Update_Resources(_float3& low, _float3& high)
{
	if (m_iNumPresentVtx + 2 > m_iNumVertices) {
		_uint iNumOverflow = (m_iNumPresentVtx + 2) - m_iNumVertices;
		if (iNumOverflow % 2 != 0) {
			++iNumOverflow;
		}

		m_iNumPresentVtx -= iNumOverflow;
		memmove(m_pVtxPositions, m_pVtxPositions + iNumOverflow, sizeof(_float3) * m_iNumPresentVtx);
	}

	XMStoreFloat3(&m_pVtxPositions[m_iNumPresentVtx], XMLoadFloat3(&low));
	XMStoreFloat3(&m_pVtxPositions[m_iNumPresentVtx+1], XMLoadFloat3(&high));

	m_iNumPresentVtx += 2;
}

void CVIBuffer_Trail::CatMullrom_Resources(_float3& low, _float3& high)
{
	if (m_iNumPresentVtx < 8){ // 위 4개 아래 4개 총4쌍의 점이 있어야 곡선을 태울 수 있음
		return;
	}
	m_iEndIndex = m_iNumCatmullrom * 2 + m_iNumPresentVtx;
	if (m_iEndIndex + 1 >= m_iNumVertices){
		return;
	}

	m_iCatMullromIndex[2] = m_iEndIndex - 2; // 끝끝점
	m_iCatMullromIndex[3] = m_iEndIndex; // 끝점

	m_pVtxPositions[m_iEndIndex - 2] = m_pVtxPositions[m_iNumPresentVtx - 2];
	m_pVtxPositions[m_iEndIndex - 1] = m_pVtxPositions[m_iNumPresentVtx - 1];

	XMStoreFloat3(&m_pVtxPositions[m_iEndIndex], XMLoadFloat3(&low));
	XMStoreFloat3(&m_pVtxPositions[m_iEndIndex + 1], XMLoadFloat3(&high));

	for (_uint i = 0; i < m_iNumCatmullrom; ++i)
	{
		_uint iIndex = i * 2 + m_iNumPresentVtx - 2;    
		if (iIndex + 1 >= m_iNumVertices) {
			break;
		}
		_float fWeight = float(i + 1) / (m_iNumCatmullrom + 1);

		XMStoreFloat3(&m_pVtxPositions[iIndex], XMVectorCatmullRom(
			XMLoadFloat3(&m_pVtxPositions[m_iCatMullromIndex[0]]),
			XMLoadFloat3(&m_pVtxPositions[m_iCatMullromIndex[1]]),
			XMLoadFloat3(&m_pVtxPositions[m_iCatMullromIndex[2]]),
			XMLoadFloat3(&m_pVtxPositions[m_iCatMullromIndex[3]]), fWeight));

		XMStoreFloat3(&m_pVtxPositions[iIndex + 1], XMVectorCatmullRom(
			XMLoadFloat3(&m_pVtxPositions[m_iCatMullromIndex[0] + 1]),
			XMLoadFloat3(&m_pVtxPositions[m_iCatMullromIndex[1] + 1]),
			XMLoadFloat3(&m_pVtxPositions[m_iCatMullromIndex[2] + 1]),
			XMLoadFloat3(&m_pVtxPositions[m_iCatMullromIndex[3] + 1]), fWeight));
	}
	
	m_iNumPresentVtx = m_iEndIndex + 2;
	m_iCatMullromIndex[0] = m_iCatMullromIndex[1];
	m_iCatMullromIndex[1] = m_iCatMullromIndex[2];
}

void CVIBuffer_Trail::MakeDaggerPair(_fmatrix matWorld, _float3& low, _float3& high) 
{
	_vector vLow = XMVectorSet(0.f, 0.f, 0.f, 1.f);
	_vector vHigh = XMVectorSet(0.f, -1.f, 0.f, 1.f);
	XMStoreFloat3(&low, XMVector3TransformCoord(vLow, matWorld));
	XMStoreFloat3(&high, XMVector3TransformCoord(vHigh, matWorld));
}


void CVIBuffer_Trail::Initialize_Trail()
{
	m_iNumPresentVtx = 0;
	m_iEndIndex = 0;
	m_iNumCatmullrom = 8;
	m_iCatMullromIndex[0] = 0;
	m_iCatMullromIndex[1] = 2;
	m_iCatMullromIndex[2] = 4;
	m_iCatMullromIndex[3] = 6;
	memset(m_pVtxPositions, 0, sizeof(_float3) * m_iNumVertices);
	memset(m_pTexCoord, 0, sizeof(_float2) * m_iNumVertices);
}

void CVIBuffer_Trail::Update_Trail(_fmatrix matCurrentWorld)
{
	_float3 fLow{}, fHigh;
	MakeDaggerPair(matCurrentWorld, fLow, fHigh);
	Update_Resources(fLow, fHigh);
	//CatMullrom_Resources(fLow, fHigh);


	_uint active = m_iNumPresentVtx;
	_uint activePairs = active / 2;
	if (activePairs >= 2) {
		for (_uint iKnot = 0; iKnot < activePairs; ++iKnot) {
			_float u = (_float)iKnot / (_float)(activePairs - 1); // 전체 UV에서 현재 노트가 위치한 u구하기
			_uint iPair0 = 2 * iKnot;
			_uint iPair1 = iPair0 + 1;
			m_pTexCoord[iPair0] = { u, 1.f };
			m_pTexCoord[iPair1] = { u, 0.f };
		}
	}

	D3D11_MAPPED_SUBRESOURCE SubResource{};
	m_pContext->Map(m_pVB_Trail, 0, D3D11_MAP_WRITE_DISCARD, 0, &SubResource);

	VTXPOSTEX* pVertices = static_cast<VTXPOSTEX*>(SubResource.pData);
	for (_uint i = 0; i < m_iNumPresentVtx; ++i) {
		pVertices[i].vPosition = m_pVtxPositions[i];
		pVertices[i].vTexcoord = m_pTexCoord[i];
	}
	m_pContext->Unmap(m_pVB_Trail, 0);
}

HRESULT CVIBuffer_Trail::Render()
{
	if (m_iNumPresentVtx < 4){
		return S_OK;
	}

	_uint iNumPair = m_iNumPresentVtx / 2;
	_uint activeIndices = (iNumPair - 1) * 6;

	m_pContext->DrawIndexed(activeIndices, 0, 0);
	return S_OK;
}

HRESULT CVIBuffer_Trail::Initialize_Prototype()
{
	m_iNumVertexBuffers = 1;
	m_iNumVertices = 36;
	m_iVertexStride = sizeof(VTXPOSTEX);

	m_iNumIndices = ((m_iNumVertices / 2) - 1) * 6;
	m_iIndexStride = sizeof(_uint);

	m_eIndexFormat = DXGI_FORMAT_R32_UINT;
	m_ePrimitive = D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST;


#pragma region IDX_BUFFER
	D3D11_BUFFER_DESC IBDesc{};
	IBDesc.ByteWidth = m_iIndexStride * m_iNumIndices;
	IBDesc.Usage = D3D11_USAGE_IMMUTABLE;
	IBDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	IBDesc.CPUAccessFlags = 0;
	IBDesc.MiscFlags = 0;
	IBDesc.StructureByteStride = m_iIndexStride;


	_uint* pIndices = new _uint[m_iNumIndices]{};
	_uint iIndex = 0;
	for (_uint iStartIndex = 0; iStartIndex < (m_iNumVertices / 2) - 1; ++iStartIndex)
	{
		_uint i0 = iStartIndex * 2;
		_uint i1 = i0 + 1;
		_uint i2 = i0 + 2;
		_uint i3 = i0 + 3;

		pIndices[iIndex++] = i0;
		pIndices[iIndex++] = i1;
		pIndices[iIndex++] = i2;
		pIndices[iIndex++] = i2;
		pIndices[iIndex++] = i1;
		pIndices[iIndex++] = i3;
	}



	D3D11_SUBRESOURCE_DATA InitialIBData{};
	InitialIBData.pSysMem = pIndices;

	if (FAILED(m_pDevice->CreateBuffer(&IBDesc, &InitialIBData, &m_pIB))) {
		return E_FAIL;
	}
	Safe_Delete_Array(pIndices);
#pragma endregion



	return S_OK;
}

HRESULT CVIBuffer_Trail::Bind_Resources()
{
	ID3D11Buffer* VertexBuffers[] = { m_pVB_Trail };
	_uint		VertexStrides[] = { m_iVertexStride };
	_uint		Offsets[] = { 0 };
	m_pContext->IASetVertexBuffers(0, m_iNumVertexBuffers, VertexBuffers, VertexStrides, Offsets);
	m_pContext->IASetIndexBuffer(m_pIB, m_eIndexFormat, 0);
	m_pContext->IASetPrimitiveTopology(m_ePrimitive);
	return S_OK;
}

HRESULT CVIBuffer_Trail::Initialize(void* pArg)
{
#pragma region VTX_BUFFER
	D3D11_BUFFER_DESC VBDesc{};
	VBDesc.ByteWidth = m_iVertexStride * m_iNumVertices;
	VBDesc.Usage = D3D11_USAGE_DYNAMIC;
	VBDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	VBDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	VBDesc.MiscFlags = 0;
	VBDesc.StructureByteStride = m_iVertexStride;


	if (FAILED(m_pDevice->CreateBuffer(&VBDesc, nullptr , &m_pVB_Trail))) {
		return E_FAIL;
	}
#pragma endregion

	m_pTexCoord = new _float2[m_iNumVertices]{};
	m_pVtxPositions = new _float3[m_iNumVertices]{};
	Initialize_Trail();
	return S_OK;
}

CVIBuffer_Trail* CVIBuffer_Trail::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CVIBuffer_Trail* pInstance = new CVIBuffer_Trail(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CVIBuffer_Trail");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CVIBuffer_Trail* CVIBuffer_Trail::Clone(void* pArg, CGameObject* pOwner)
{
	CVIBuffer_Trail* pInstance = new CVIBuffer_Trail(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CVIBuffer_Trail");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CVIBuffer_Trail::Free()
{
	__super::Free();

	if (true == m_bCloned) {
		Safe_Delete_Array(m_pTexCoord);
		Safe_Delete_Array(m_pVtxPositions);
	}
	SAFE_RELEASE(m_pVB_Trail);
}

void CVIBuffer_Trail::Describe_Entity()
{
}
