#include "pch.h"
#include "VIBuffer_Instance_Point.h"
#include "GameInstance.h"

CVIBuffer_Instance_Point::CVIBuffer_Instance_Point(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CVIBuffer_Instance{ pDevice, pContext }
{
}

CVIBuffer_Instance_Point::CVIBuffer_Instance_Point(const CVIBuffer_Instance_Point& rhs)
	: CVIBuffer_Instance(rhs)
{

}

HRESULT CVIBuffer_Instance_Point::Initialize_Prototype()
{
//	m_iNumVertexBuffers = 2;
//	m_iNumVertices = 1;
//	m_iVertexStride = sizeof(VTXPOS);
//
//	m_iNumIndices = 0;
//	m_iIndexStride = 0;
//
//
//	m_ePrimitive = D3D_PRIMITIVE_TOPOLOGY_POINTLIST;
//
//#pragma region VERTEX_BUFFER
//	D3D11_BUFFER_DESC		VBDesc{};
//	VBDesc.ByteWidth = m_iVertexStride * m_iNumVertices;
//	VBDesc.Usage = D3D11_USAGE_DEFAULT;
//	VBDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
//	VBDesc.StructureByteStride = m_iVertexStride;
//	VBDesc.CPUAccessFlags = 0;
//	VBDesc.MiscFlags = 0;
//
//	VTXPOS* pVertices = new VTXPOS[m_iNumVertices];
//	ZeroMemory(pVertices, sizeof(VTXPOS) * m_iNumVertices);
//
//	m_pVertexPositions = new _float3[m_iNumVertices];
//	ZeroMemory(m_pVertexPositions, sizeof(_float3) * m_iNumVertices);
//
//	m_pVertexPositions[0] = pVertices[0].vPosition = _float3(0.0f, 0.0f, 0.f);
//
//	D3D11_SUBRESOURCE_DATA	InitialVBData{};
//	InitialVBData.pSysMem = pVertices;
//
//	if (FAILED(m_pDevice->CreateBuffer(&VBDesc, &InitialVBData, &m_pVB))) {
//		return E_FAIL;
//	}
//
//	Safe_Delete_Array(pVertices);
//
//#pragma endregion
//#pragma region INSTANCE_BUFFER
//	const POINT_INSTANCE_DESC* pDesc = static_cast<const POINT_INSTANCE_DESC*>(pInstanceDesc);
//	m_vPivot = pDesc->vPivot;
//	m_isLoop = pDesc->isLoop;
//	m_iNumInstance = pDesc->iNumInstance;
//	m_iInstanceStride = sizeof(VTX_INSTANCE_PARTICLE);
//	m_iNumIndexPerInstance = 6;
//
//	m_InstanceBufferDesc.ByteWidth = m_iInstanceStride * m_iNumInstance;
//	m_InstanceBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
//	m_InstanceBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
//	m_InstanceBufferDesc.StructureByteStride = m_iInstanceStride;
//	m_InstanceBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
//	m_InstanceBufferDesc.MiscFlags = 0;
//
//	m_pInstanceVertices = new VTX_INSTANCE_PARTICLE[m_iNumInstance];
//	ZeroMemory(m_pInstanceVertices, sizeof(VTX_INSTANCE_PARTICLE) * m_iNumInstance);
//
//	m_pSpeeds = new _float[m_iNumInstance];
//	ZeroMemory(m_pSpeeds, sizeof(_float) * m_iNumInstance);
//
//
//	for (size_t i = 0; i < m_iNumInstance; i++)
//	{
//		_float			fScale = m_pGameInstance->Random_Float(pDesc->vSize.x, pDesc->vSize.y);
//
//		m_pInstanceVertices[i].vRight = _float4(fScale, 0.f, 0.f, 0.f);
//		m_pInstanceVertices[i].vUp = _float4(0.f, fScale, 0.f, 0.f);
//		m_pInstanceVertices[i].vLook = _float4(0.f, 0.f, fScale, 0.f);
//		m_pInstanceVertices[i].vTranslation = _float4(
//			m_pGameInstance->Random_Float(pDesc->vCenter.x - pDesc->vRange.x * 0.5f, pDesc->vCenter.x + pDesc->vRange.x * 0.5f),
//			m_pGameInstance->Random_Float(pDesc->vCenter.y - pDesc->vRange.y * 0.5f, pDesc->vCenter.y + pDesc->vRange.y * 0.5f),
//			m_pGameInstance->Random_Float(pDesc->vCenter.z - pDesc->vRange.z * 0.5f, pDesc->vCenter.z + pDesc->vRange.z * 0.5f),
//			1.f);
//
//		m_pInstanceVertices[i].vLifeTime = _float2(0.0f, m_pGameInstance->Random_Float(pDesc->vLifeTime.x, pDesc->vLifeTime.y));
//
//
//
//		m_pSpeeds[i] = m_pGameInstance->Random_Float(pDesc->vSpeed.x, pDesc->vSpeed.y);
//	}
//
//	m_InstanceInitialDesc.pSysMem = m_pInstanceVertices;
//
//#pragma endregion

	return S_OK;
}

HRESULT CVIBuffer_Instance_Point::Initialize(void* pArg)
{
	PARTICLE_DESC* pDesc = static_cast<PARTICLE_DESC*>(pArg);

	{

			m_iNumVertexBuffers = pDesc->Info.iNumVertexBuffers;
			m_iNumVertices = pDesc->Info.iNumVertices;
			m_iVertexStride = pDesc->Info.iVertexStride;
		
			m_iNumIndices = 0;
			m_iIndexStride = 0;
		
			m_ePrimitive = pDesc->Info.ePrimitive;
		
		#pragma region VERTEX_BUFFER
			D3D11_BUFFER_DESC		VBDesc{};
			VBDesc.ByteWidth = m_iVertexStride * m_iNumVertices;
			VBDesc.Usage = D3D11_USAGE_DEFAULT;
			VBDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
			VBDesc.StructureByteStride = m_iVertexStride;
			VBDesc.CPUAccessFlags = 0;
			VBDesc.MiscFlags = 0;
		
			VTXPOS* pVertices = new VTXPOS[m_iNumVertices];
			ZeroMemory(pVertices, sizeof(VTXPOS) * m_iNumVertices);
		
			m_pVertexPositions = new _float3[m_iNumVertices];
			ZeroMemory(m_pVertexPositions, sizeof(_float3) * m_iNumVertices);
		
			m_pVertexPositions[0] = pVertices[0].vPosition = _float3(0.0f, 0.0f, 0.f);
		
			D3D11_SUBRESOURCE_DATA	InitialVBData{};
			InitialVBData.pSysMem = pVertices;
		
			if (FAILED(m_pDevice->CreateBuffer(&VBDesc, &InitialVBData, &m_pVB))) {
				return E_FAIL;
			}
		
			Safe_Delete_Array(pVertices);
		
		#pragma endregion
		#pragma region INSTANCE_BUFFER
			m_vPivot = pDesc->Info.vPivot;
			m_isLoop = pDesc->Info.isLoop;
			m_iNumInstance = pDesc->Info.iNumInstance;
			m_iInstanceStride = pDesc->Info.iInstanceStride;
			m_iNumIndexPerInstance = pDesc->Info.iNumIndexPerInstance;
		
			m_InstanceBufferDesc.ByteWidth = m_iInstanceStride * m_iNumInstance;
			m_InstanceBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
			m_InstanceBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
			m_InstanceBufferDesc.StructureByteStride = m_iInstanceStride;
			m_InstanceBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
			m_InstanceBufferDesc.MiscFlags = 0;
		
			m_pInstanceVertices = new VTX_INSTANCE_PARTICLE[m_iNumInstance];
			ZeroMemory(m_pInstanceVertices, sizeof(VTX_INSTANCE_PARTICLE) * m_iNumInstance);
		
			m_pSpeeds = new _float[m_iNumInstance];
			ZeroMemory(m_pSpeeds, sizeof(_float) * m_iNumInstance);
		
		
			for (size_t i = 0; i < m_iNumInstance; i++)
			{
				_float			fScale = m_pGameInstance->Random_Float(pDesc->Info.vSize.x, pDesc->Info.vSize.y);
		
				m_pInstanceVertices[i].vRight = _float4(fScale, 0.f, 0.f, 0.f);
				m_pInstanceVertices[i].vUp = _float4(0.f, fScale, 0.f, 0.f);
				m_pInstanceVertices[i].vLook = _float4(0.f, 0.f, fScale, 0.f);
				m_pInstanceVertices[i].vTranslation = _float4(
					m_pGameInstance->Random_Float(pDesc->Info.vCenter.x - pDesc->Info.vRange.x * 0.5f, pDesc->Info.vCenter.x + pDesc->Info.vRange.x * 0.5f),
					m_pGameInstance->Random_Float(pDesc->Info.vCenter.y - pDesc->Info.vRange.y * 0.5f, pDesc->Info.vCenter.y + pDesc->Info.vRange.y * 0.5f),
					m_pGameInstance->Random_Float(pDesc->Info.vCenter.z - pDesc->Info.vRange.z * 0.5f, pDesc->Info.vCenter.z + pDesc->Info.vRange.z * 0.5f),
					1.f);
		
				m_pInstanceVertices[i].vLifeTime = _float2(0.0f, m_pGameInstance->Random_Float(pDesc->Info.vLifeTime.x, pDesc->Info.vLifeTime.y));
		
				m_pSpeeds[i] = m_pGameInstance->Random_Float(pDesc->Info.vSpeed.x, pDesc->Info.vSpeed.y);
			}
		
			m_InstanceInitialDesc.pSysMem = m_pInstanceVertices;
		
		#pragma endregion
	}

	m_Resources = pDesc->Resources;
	SAFE_ADDREF(m_Resources.pDiffuseSRV);
	SAFE_ADDREF(m_Resources.pDisolveSRV);
	SAFE_ADDREF(m_Resources.pMaskingSRV);

	if (FAILED(m_pDevice->CreateBuffer(&m_InstanceBufferDesc, &m_InstanceInitialDesc, &m_pVBInstance))){
		return E_FAIL;
	}


	return S_OK;
}

HRESULT CVIBuffer_Instance_Point::Bind_SRV(CShader* pShader, const _char* pConstantName, _uint iIndex)
{
	return pShader->Bind_SRV(pConstantName, Get_SRV(iIndex));
}


ID3D11ShaderResourceView*  CVIBuffer_Instance_Point::Get_SRV(_uint iIndex)
{
	switch (iIndex)
	{
	case 0:
		return m_Resources.pDiffuseSRV;
		break;
	case 1:
		return m_Resources.pMaskingSRV;
		break;
	case 2:
		return m_Resources.pDisolveSRV;
		break;
	default:
		break;
	}
	return nullptr;
}

HRESULT CVIBuffer_Instance_Point::Bind_Resources()
{


	ID3D11Buffer* VertexBuffers[] = {
		   m_pVB,
		   m_pVBInstance,
	};

	_uint		VertexStrides[] = {
		m_iVertexStride,
		m_iInstanceStride,
	};

	_uint		Offsets[] = {
		0,
		0
	};

	m_pContext->IASetVertexBuffers(0, m_iNumVertexBuffers, VertexBuffers, VertexStrides, Offsets);

	m_pContext->IASetPrimitiveTopology(m_ePrimitive);

	return S_OK;
}

HRESULT CVIBuffer_Instance_Point::Render()
{
	m_pContext->DrawInstanced(1, m_iNumInstance, 0, 0);

	return S_OK;
}

void CVIBuffer_Instance_Point::Drop(_float fTimeDelta)
{
	D3D11_MAPPED_SUBRESOURCE		SubResource{};

	m_pContext->Map(m_pVBInstance, 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &SubResource);

	VTX_INSTANCE_PARTICLE* pVertices = static_cast<VTX_INSTANCE_PARTICLE*>(SubResource.pData);

	for (size_t i = 0; i < m_iNumInstance; i++)
	{
		pVertices[i].vTranslation.y -= m_pSpeeds[i] * fTimeDelta;
		pVertices[i].vLifeTime.x += fTimeDelta;

		if (true == m_isLoop &&
			pVertices[i].vLifeTime.x >= pVertices[i].vLifeTime.y)
		{
			pVertices[i].vLifeTime.x = 0.f;
			pVertices[i].vTranslation = m_pInstanceVertices[m_pGameInstance->Random_Int(0, m_iNumInstance)].vTranslation;
		}
	}

	m_pContext->Unmap(m_pVBInstance, 0);
}

void CVIBuffer_Instance_Point::Spread(_float fTimeDelta)
{
	D3D11_MAPPED_SUBRESOURCE		SubResource{};

	m_pContext->Map(m_pVBInstance, 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &SubResource);

	VTX_INSTANCE_PARTICLE* pVertices = static_cast<VTX_INSTANCE_PARTICLE*>(SubResource.pData);

	for (size_t i = 0; i < m_iNumInstance; i++)
	{
		_vector		vDir = XMVectorSetW(XMLoadFloat4(&pVertices[i].vTranslation) - XMLoadFloat3(&m_vPivot), 0.f);

		XMStoreFloat4(&pVertices[i].vTranslation, XMLoadFloat4(&pVertices[i].vTranslation) + XMVector3Normalize(vDir) * m_pSpeeds[i] * fTimeDelta);

		pVertices[i].vLifeTime.x += fTimeDelta;

		if (true == m_isLoop &&
			pVertices[i].vLifeTime.x >= pVertices[i].vLifeTime.y)
		{
			pVertices[i].vLifeTime.x = 0.f;
			pVertices[i].vTranslation = m_pInstanceVertices[m_pGameInstance->Random_Int(0, m_iNumInstance)].vTranslation;
		}
	}

	m_pContext->Unmap(m_pVBInstance, 0);
}

void CVIBuffer_Instance_Point::Throw(_float fTimeDelta)
{
	D3D11_MAPPED_SUBRESOURCE		SubResource{};

	m_pContext->Map(m_pVBInstance, 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &SubResource);

	VTX_INSTANCE_PARTICLE* pVertices = static_cast<VTX_INSTANCE_PARTICLE*>(SubResource.pData);

	for (size_t i = 0; i < m_iNumInstance; i++)
	{
		_vector		vDir = XMVectorSetW(XMLoadFloat4(&m_pInstanceVertices[i].vTranslation) - XMLoadFloat3(&m_vPivot), 0.f);

		XMStoreFloat4(&pVertices[i].vTranslation, XMLoadFloat4(&pVertices[i].vTranslation) + XMVector3Normalize(vDir) * m_pSpeeds[i] * fTimeDelta + XMVectorSet(0.f, -(pVertices[i].vLifeTime.x * GRAVITY * 0.01f), 0.f, 0.f));

		pVertices[i].vLifeTime.x += fTimeDelta;

		if (true == m_isLoop &&
			pVertices[i].vLifeTime.x >= pVertices[i].vLifeTime.y)
		{
			pVertices[i].vLifeTime.x = 0.f;
			pVertices[i].vTranslation = m_pInstanceVertices[m_pGameInstance->Random_Int(0, m_iNumInstance)].vTranslation;
		}
	}

	m_pContext->Unmap(m_pVBInstance, 0);
}

CVIBuffer_Instance_Point* CVIBuffer_Instance_Point::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CVIBuffer_Instance_Point* pInstance = new CVIBuffer_Instance_Point(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CVIBuffer_Instance_Point");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}


CVIBuffer_Instance_Point* CVIBuffer_Instance_Point::Clone(void* pArg, CGameObject* pOwner)
{
	CVIBuffer_Instance_Point* pInstance = new CVIBuffer_Instance_Point(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CVIBuffer_Instance_Point");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CVIBuffer_Instance_Point::Free()
{
	__super::Free();

	if (false == m_bCloned)
	{
		Safe_Delete_Array(m_pInstanceVertices);
		Safe_Delete_Array(m_pSpeeds);
	}
	SAFE_RELEASE(m_pVB);
	SAFE_RELEASE(m_pVBInstance);
	SAFE_RELEASE(m_Resources.pDiffuseSRV);
	SAFE_RELEASE(m_Resources.pDisolveSRV);
	SAFE_RELEASE(m_Resources.pMaskingSRV);
}

void CVIBuffer_Instance_Point::Describe_Entity()
{
}
