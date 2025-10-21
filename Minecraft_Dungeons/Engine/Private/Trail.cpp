#include "pch.h"
#include "Trail.h"

CTrail::CTrail(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CComponent(pDevice, pContext)
{
}

CTrail::CTrail(const CTrail& rhs)
	: CComponent(rhs),
	m_pIB(rhs.m_pIB),
	m_iNumVertices(rhs.m_iNumVertices),
	m_iNumIndices(rhs.m_iNumIndices)
{
	SAFE_ADDREF(m_pIB);
}

void CTrail::Initialize_Trail()
{
	m_iNumPresent = 0;
	m_iEndIndex = 0;
	memset(m_pVTXPOSTEXs, 0, sizeof(VTXPOSTEX) * m_iNumVertices);
}

void CTrail::Update_Resources(_fmatrix matCurrentWorld)
{
	_vector vHigh = XMVectorSet(0.f, -1.f, 0.f, 1.f);
	_vector vLow = XMVectorSet(0.f, 0.f, 0.f, 1.f);
	XMStoreFloat3(&m_pVTXPOSTEXs[m_iNumPresent + 1].vPosition, XMVector3TransformCoord(vHigh, matCurrentWorld));
	XMStoreFloat3(&m_pVTXPOSTEXs[m_iNumPresent].vPosition, XMVector3TransformCoord(vLow, matCurrentWorld));

	m_iNumPresent += 2;
}

void CTrail::Update_Trail(_fmatrix matCurrentWorld, _bool bMakeTrail)
{
	if (true == bMakeTrail) {
		if (m_iNumPresent + 2 >= m_iNumVertices) {
			m_iNumPresent -= 2;
			memmove(m_pVTXPOSTEXs, m_pVTXPOSTEXs + 2, sizeof(VTXPOSTEX) * m_iNumPresent);
		}
		Update_Resources(matCurrentWorld);
	}
	else if (0 != m_iNumPresent) {
		m_iNumPresent -= 2;
		memmove(m_pVTXPOSTEXs, m_pVTXPOSTEXs + 2, sizeof(VTXPOSTEX) * m_iNumPresent);
	}

	_uint iNumActivatedPairs = m_iNumPresent >> 1; // [1, (m_iNumVertices - 2) >> 1]
	if (iNumActivatedPairs < 2) { return; } // 시작한지 얼마 안돼서 정점 갯수가 4 미만인 경우 얼리 리턴

	{ // uv 매핑
		for (_uint iIndex = 0; iIndex < iNumActivatedPairs; ++iIndex) {
			_float u = (_float)iIndex / (_float)(iNumActivatedPairs - 1);
			// 전체 UV에서 현재 노트가 위치한 u구하기 ( uv 늘이기 )

			_uint iIndexLow = iIndex << 1;
			_uint iIndexHigh = iIndexLow + 1;

			m_pVTXPOSTEXs[iIndexHigh].vTexcoord = { u, 0.f };
			m_pVTXPOSTEXs[iIndexLow].vTexcoord = { u, 1.f };
		}
	}
	{ // Lock UnLock
		D3D11_MAPPED_SUBRESOURCE SubResource{};
		m_pContext->Map(m_pVB, 0, D3D11_MAP_WRITE_DISCARD, 0, &SubResource);

		VTXPOSTEX* pVertices = static_cast<VTXPOSTEX*>(SubResource.pData);
		for (_uint i = 0; i < m_iNumPresent; ++i) {
			pVertices[i] = m_pVTXPOSTEXs[i];
		}
		m_pContext->Unmap(m_pVB, 0);
	}
}

HRESULT CTrail::Render()
{
	if (m_iNumPresent < 4){ return S_OK; }

	ID3D11Buffer*	VertexBuffers[] = { m_pVB };
	_uint			VertexStrides[] = { sizeof(VTXPOSTEX) };
	_uint			Offsets[] = { 0 };
	
	m_pContext->IASetVertexBuffers(0, 1, VertexBuffers, VertexStrides, Offsets);
	m_pContext->IASetIndexBuffer(m_pIB, DXGI_FORMAT_R32_UINT, 0);
	m_pContext->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	
	_uint iNumPair = m_iNumPresent >> 1;
	_uint activeIndices = (iNumPair - 1) * 6;

	m_pContext->DrawIndexed(activeIndices, 0, 0);
	return S_OK;
}

_bool CTrail::IsRenderable()
{
	return (m_iNumPresent < 4);
}

HRESULT CTrail::Initialize_Prototype()
{
	m_iNumVertices = 36;
	m_iNumIndices = ((m_iNumVertices / 2) - 1) * 6;

#pragma region IDX_BUFFER
	D3D11_BUFFER_DESC IBDesc{};
	IBDesc.ByteWidth = sizeof(_uint) * m_iNumIndices;
	IBDesc.Usage = D3D11_USAGE_IMMUTABLE;
	IBDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	IBDesc.CPUAccessFlags = 0;
	IBDesc.MiscFlags = 0;
	IBDesc.StructureByteStride = sizeof(_uint);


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

HRESULT CTrail::Initialize(void* pArg)
{
#pragma region VTX_BUFFER
	D3D11_BUFFER_DESC VBDesc{};
	VBDesc.ByteWidth = sizeof(VTXPOSTEX) * m_iNumVertices;
	VBDesc.Usage = D3D11_USAGE_DYNAMIC;
	VBDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	VBDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	VBDesc.MiscFlags = 0;
	VBDesc.StructureByteStride = sizeof(VTXPOSTEX);

	m_pVTXPOSTEXs = new VTXPOSTEX[m_iNumVertices]{};
	if (FAILED(m_pDevice->CreateBuffer(&VBDesc, nullptr , &m_pVB))) {
		return E_FAIL;
	}
#pragma endregion

	Initialize_Trail();
	return S_OK;
}

CTrail* CTrail::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CTrail* pInstance = new CTrail(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CTrail");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CTrail* CTrail::Clone(void* pArg, CGameObject* pOwner)
{
	CTrail* pInstance = new CTrail(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CTrail");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CTrail::Free()
{
	__super::Free();

	if (true == m_bCloned) {
		Safe_Delete_Array(m_pVTXPOSTEXs);
	}
	SAFE_RELEASE(m_pVB);
	SAFE_RELEASE(m_pIB);
}

void CTrail::Describe_Entity()
{
}
