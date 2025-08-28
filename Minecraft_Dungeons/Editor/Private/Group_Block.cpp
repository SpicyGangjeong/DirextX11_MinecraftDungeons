#include "pch.h"
#include "Group_Block.h"

#include "GameInstance.h"


CGroup_Block::CGroup_Block(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CGroup_Block::CGroup_Block(const CGroup_Block& rhs)
	: CGameObject(rhs)
	, m_pVertexBuffer(rhs.m_pVertexBuffer),
	m_pIndexBuffer(rhs.m_pIndexBuffer)
{
}

HRESULT CGroup_Block::Initialize_Prototype()
{

	m_iVertexCount = 24;
	_uint VertexStride = sizeof(VTXBLOCK);
	VTXBLOCK* pVertices = new VTXBLOCK[24];
	memset(pVertices, 0, sizeof(VTXBLOCK) * 24);

	pVertices[0].vPosition = { -0.5f, 0.5f, -0.5f };
	pVertices[1].vPosition = { 0.5f, 0.5f, -0.5f };
	pVertices[2].vPosition = { 0.5f, 0.5f, 0.5f };
	pVertices[3].vPosition = { -0.5f, 0.5f, 0.5f };

	pVertices[0].vTexcoord = { 1.f, 0.f };
	pVertices[1].vTexcoord = { 0.f, 0.f };
	pVertices[2].vTexcoord = { 0.f, 1.f };
	pVertices[3].vTexcoord = { 1.f, 1.f };
	for (int i = 0; i < 4; ++i) { 
		pVertices[i].vNormal = { 0,1,0 }; 
		pVertices[i].vTangent = { 1,0,0 }; 
	}


	pVertices[4].vPosition = { -0.5f, -0.5f, 0.5f };
	pVertices[5].vPosition = { 0.5f, -0.5f, 0.5f };
	pVertices[6].vPosition = { 0.5f, 0.5f, 0.5f };
	pVertices[7].vPosition = { -0.5f, 0.5f, 0.5f };

	pVertices[4].vTexcoord = { 1.f, 1.f };
	pVertices[5].vTexcoord = { 1.f, 0.f };
	pVertices[6].vTexcoord = { 0.f, 0.f };
	pVertices[7].vTexcoord = { 0.f, 1.f };
	for (int i = 4; i < 8; ++i) { 
		pVertices[i].vNormal = { 0,0,1 };
		pVertices[i].vTangent = { 1,0,0 };
	}


	pVertices[8].vPosition = { 0.5f, -0.5f, 0.5f };
	pVertices[9].vPosition = { 0.5f, 0.5f, 0.5f };
	pVertices[10].vPosition = { 0.5f, 0.5f, -0.5f };
	pVertices[11].vPosition = { 0.5f, -0.5f, -0.5f };

	pVertices[8].vTexcoord	= { 1.f, 1.f };
	pVertices[9].vTexcoord	= { 1.f, 0.f };
	pVertices[10].vTexcoord = { 0.f, 0.f };
	pVertices[11].vTexcoord = { 0.f, 1.f };
	for (int i = 8; i < 12; ++i) { 
		pVertices[i].vNormal = { 1,0,0 };
		pVertices[i].vTangent = { 0,0,-1 };
	}


	pVertices[12].vPosition = { 0.5f, -0.5f, -0.5f };
	pVertices[13].vPosition = { -0.5f, -0.5f, -0.5f };
	pVertices[14].vPosition = { -0.5f, -0.5f, 0.5f };
	pVertices[15].vPosition = { 0.5f, -0.5f, 0.5f };

	pVertices[12].vTexcoord = { 1.f, 0.f };
	pVertices[13].vTexcoord = { 0.f, 0.f };
	pVertices[14].vTexcoord = { 0.f, 1.f };
	pVertices[15].vTexcoord = { 1.f, 1.f };
	for (int i = 12; i < 16; ++i) { 
		pVertices[i].vNormal = { 0,-1,0 };
		pVertices[i].vTangent = { 1,0,0 };
	}


	pVertices[16].vPosition = { -0.5f, -0.5f, -0.5f };
	pVertices[17].vPosition = { -0.5f, 0.5f, -0.5f };
	pVertices[18].vPosition = { -0.5f, 0.5f, 0.5f };
	pVertices[19].vPosition = { -0.5f, -0.5f, 0.5f };

	pVertices[16].vTexcoord = { 1.f, 1.f };
	pVertices[17].vTexcoord = { 1.f, 0.f };
	pVertices[18].vTexcoord = { 0.f, 0.f };
	pVertices[19].vTexcoord = { 0.f, 1.f };
	for (int i = 16; i < 20; ++i) {
		pVertices[i].vNormal = { -1,0,0 };
		pVertices[i].vTangent = { 0,0,1 };
	}

	pVertices[20].vPosition = { 0.5f, -0.5f, -0.5f };
	pVertices[21].vPosition = { 0.5f, 0.5f, -0.5f };
	pVertices[22].vPosition = { -0.5f, 0.5f, -0.5f };
	pVertices[23].vPosition = { -0.5f, -0.5f, -0.5f };

	pVertices[20].vTexcoord = { 1.f, 1.f };
	pVertices[21].vTexcoord = { 1.f, 0.f };
	pVertices[22].vTexcoord = { 0.f, 0.f };
	pVertices[23].vTexcoord = { 0.f, 1.f };
	for (int i = 20; i < 24; ++i) {
		pVertices[i].vNormal = { 0,0,-1 }; 
		pVertices[i].vTangent = { -1,0,0 };
	}

	D3D11_BUFFER_DESC VBDesc{}, IBDesc{};
	D3D11_SUBRESOURCE_DATA VBRes{}, IBRes{};

	VBDesc.ByteWidth = VertexStride * m_iVertexCount;
	VBDesc.Usage = D3D11_USAGE_IMMUTABLE;
	VBDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	VBDesc.StructureByteStride = VertexStride;
	VBDesc.CPUAccessFlags = 0;
	VBDesc.MiscFlags = 0;

	VBRes.pSysMem = pVertices;
	if (FAILED(m_pDevice->CreateBuffer(&VBDesc, &VBRes, &m_pVertexBuffer))) {
		return E_FAIL;
	}
	Safe_Delete_Array(pVertices);
	
	_uint iIndexStride = sizeof(_uint);
	_uint iNumIndices = 36;

	IBDesc.ByteWidth = iIndexStride * iNumIndices;
	IBDesc.Usage = D3D11_USAGE_IMMUTABLE;
	IBDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;
	IBDesc.CPUAccessFlags = 0;
	IBDesc.MiscFlags = 0;
	IBDesc.StructureByteStride = iIndexStride;


	_uint* pIndices = new _uint[iNumIndices]{};

	pIndices[0] = 1;
	pIndices[1] = 0;
	pIndices[2] = 3;

	pIndices[3] = 2;
	pIndices[4] = 1;
	pIndices[5] = 3;

	pIndices[6] = 6	;
	pIndices[7] = 5	;
	pIndices[8] = 4	;

	pIndices[9] = 4	;
	pIndices[10] = 7;
	pIndices[11] = 6;
					
	pIndices[12] = 1;
	pIndices[13] = 9;
	pIndices[14] = 8;
					
	pIndices[15] = 8;
	pIndices[16] = 11;
	pIndices[17] = 10;
					 
	pIndices[18] = 13;
	pIndices[19] = 12;
	pIndices[20] = 15;
					 
	pIndices[21] = 15;
	pIndices[22] = 14;
	pIndices[23] = 13;
					 
	pIndices[24] = 18;
	pIndices[25] = 17;
	pIndices[26] = 16;
					 
	pIndices[27] = 16;
	pIndices[28] = 19;
	pIndices[29] = 18;
					 
	pIndices[30] = 22;
	pIndices[31] = 21;
	pIndices[32] = 20;
					 
	pIndices[33] = 20;
	pIndices[34] = 23;
	pIndices[35] = 22;

	IBRes.pSysMem = pIndices;

	if (FAILED(m_pDevice->CreateBuffer(&IBDesc, &IBRes, &m_pIndexBuffer))) {
		return E_FAIL;
	}
	Safe_Delete_Array(pIndices);

	return S_OK;
}

HRESULT CGroup_Block::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components(pArg)))
		return E_FAIL;


	return S_OK;
}

bool CGroup_Block::EnsureInstanceCapacity(UINT needed)
{
	if (m_pInstanceBuffer && m_InstanceCapacity >= needed) return true;

	m_InstanceCapacity = std::max<UINT>(needed, 1);

	D3D11_BUFFER_DESC desc{};
	desc.ByteWidth = sizeof(INSTANCEBLOCK) * m_InstanceCapacity;
	desc.Usage = D3D11_USAGE_DYNAMIC;
	desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	return SUCCEEDED(m_pDevice->CreateBuffer(&desc, nullptr, &m_pInstanceBuffer));
}

bool CGroup_Block::UpdateInstanceBuffer(const std::vector<INSTANCEBLOCK>& data)
{
	if (!EnsureInstanceCapacity((UINT)data.size())) return false;
	if (data.empty()) return true;

	D3D11_MAPPED_SUBRESOURCE mapped{};
	if (FAILED(m_pContext->Map(m_pInstanceBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped)))
		return false;
	memcpy(mapped.pData, data.data(), data.size() * sizeof(INSTANCEBLOCK));
	m_pContext->Unmap(m_pInstanceBuffer, 0);
	return true;
}

void CGroup_Block::Make_InstanceBuffer()
{
	m_iInstanceCount = (_int)m_Info.size();
	if (m_iInstanceCount == 0) {
		return;
	}

	INSTANCEBLOCK* pInstances = new INSTANCEBLOCK[m_iInstanceCount];
	for (int i = 0; i < m_iInstanceCount; ++i) {
		pInstances[i].vInstancePosition = { _float3((_float)m_Info[i].BlockPos[0], (_float)m_Info[i].BlockPos[1], (_float)m_Info[i].BlockPos[2]) };
		pInstances[i].fInstanceTextureIndex = m_Info[i].BlockID;
	}

	m_InstanceDesc.Usage = D3D11_USAGE_DYNAMIC;
	m_InstanceDesc.ByteWidth = sizeof(INSTANCEBLOCK) * m_iInstanceCount;
	m_InstanceDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	m_InstanceDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	m_InstanceDesc.MiscFlags = 0;
	m_InstanceDesc.StructureByteStride = 0;

	D3D11_SUBRESOURCE_DATA InitialInstanceBufferData{};
	InitialInstanceBufferData.pSysMem = pInstances;
	InitialInstanceBufferData.SysMemPitch = 0;
	InitialInstanceBufferData.SysMemSlicePitch = 0;
	if (FAILED(m_pDevice->CreateBuffer(&m_InstanceDesc, &InitialInstanceBufferData, &m_pInstanceBuffer))) {
		assert(false);
		return;
	}
	Safe_Delete_Array(pInstances);
}

void CGroup_Block::Priority_Update(_float fTimeDelta)
{

}

void CGroup_Block::Update(_float fTimeDelta)
{
}

void CGroup_Block::Late_Update(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this);
}

HRESULT CGroup_Block::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	const int count = (int)m_Info.size();
	if (count <= 0)
		return S_OK; // 그릴 게 없으면 OK 반환

	std::vector<INSTANCEBLOCK> inst(count);
	for (int i = 0; i < count; ++i)
	{
		inst[i].vInstancePosition = XMFLOAT3(
			(_float)m_Info[i].BlockPos[0],
			(_float)m_Info[i].BlockPos[1],
			(_float)m_Info[i].BlockPos[2]);
		inst[i].fInstanceTextureIndex = m_Info[i].BlockID; // 정수면 uint 권장
	}
	if (!UpdateInstanceBuffer(inst)) return E_FAIL;
	 // IA 바인딩
    UINT strides[2] = { sizeof(VTXBLOCK), sizeof(INSTANCEBLOCK) };
    UINT offsets[2] = { 0, 0 };
    ID3D11Buffer* buffers[2] = { m_pVertexBuffer, m_pInstanceBuffer };
	m_pContext->IASetVertexBuffers(0, 2, buffers, strides, offsets);
	m_pContext->IASetIndexBuffer(m_pIndexBuffer, DXGI_FORMAT_R32_UINT, 0);
	m_pContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	// 텍스처/셰이더 바인딩
	m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_DiffuseTexture", 3);
	if (FAILED(m_pShaderCom->Begin(0)))
		return E_FAIL;

	m_pContext->DrawIndexedInstanced(36, count, 0, 0, 0);

	return S_OK;
}

HRESULT CGroup_Block::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	/* Com_Texture */
	if (FAILED(Add_Component<CTexture>(ENUM_CLASS(LEVEL::STATIC),
		&m_pTextureCom,
		m_pGameInstance->Find_Textures(TEXT("Block"))))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>(ENUM_CLASS(LEVEL::STATIC),
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(FX_CUBEMESH)))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CGroup_Block::Bind_ShaderResources()
{
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matView", m_pGameInstance->Get_Transform_Float4x4(D3DTS::VIEW)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matProj", m_pGameInstance->Get_Transform_Float4x4(D3DTS::PROJ)))) {
		return E_FAIL;
	}
	//if (FAILED(m_pTextureCom->Bind_ShaderResources(m_pShaderCom, "g_DiffuseTexture", 0, UINT_MAX))) {
	//	return E_FAIL;
	//}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_DiffuseTexture", 3))) {
		return E_FAIL;
	}
	return S_OK;
}

CGroup_Block* CGroup_Block::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CGroup_Block* pInstance = new CGroup_Block(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CGroup_Block");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CGroup_Block::Clone(void* pArg, CGameObject* pOwner)
{
	CGroup_Block* pInstance = new CGroup_Block(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CGroup_Block");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CGroup_Block::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pVertexBuffer);
	SAFE_RELEASE(m_pIndexBuffer);
	SAFE_RELEASE(m_pInstanceBuffer);
	SAFE_RELEASE(m_pTextureCom);
}

void CGroup_Block::Describe_Entity()
{
}
