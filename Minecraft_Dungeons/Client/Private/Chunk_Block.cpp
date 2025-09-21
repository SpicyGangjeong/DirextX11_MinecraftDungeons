#include "pch.h"
#include "Chunk_Block.h"

#include "GameInstance.h"


CChunk_Block::CChunk_Block(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPartObject{ pDevice, pContext }
{
}

CChunk_Block::CChunk_Block(const CChunk_Block& rhs)
	: CPartObject(rhs)
{
}

HRESULT CChunk_Block::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CChunk_Block::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components(pArg)))
		return E_FAIL;


	return S_OK;
}

HRESULT CChunk_Block::CheckInstanceCapacity(_uint iNeed)
{
	if (m_pInstanceBuffer && m_InstanceCapacity >= iNeed) {
		return S_OK;
	}

	m_InstanceCapacity = max(iNeed, 1);

	D3D11_BUFFER_DESC desc{};
	desc.ByteWidth = sizeof(INSTANCEBLOCK) * m_InstanceCapacity;
	desc.Usage = D3D11_USAGE_DYNAMIC;
	desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

	if (FAILED(m_pDevice->CreateBuffer(&desc, nullptr, &m_pInstanceBuffer))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CChunk_Block::UpdateInstanceBuffer(const vector<INSTANCEBLOCK>& data)
{
	if (FAILED(CheckInstanceCapacity((UINT)data.size()))) {
		return E_FAIL;
	}
	if (data.empty()) {
		return S_OK;
	}

	D3D11_MAPPED_SUBRESOURCE mapped{};
	if (FAILED(m_pContext->Map(m_pInstanceBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mapped))) {
		return E_FAIL;
	}
	memcpy(mapped.pData, data.data(), data.size() * sizeof(INSTANCEBLOCK));
	m_pContext->Unmap(m_pInstanceBuffer, 0);
	return S_OK;
}

void CChunk_Block::Priority_Update(_float fTimeDelta)
{

}

void CChunk_Block::Update(_float fTimeDelta)
{
	XMStoreFloat4x4(&m_CombinedWorldMatrix,
		XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr()));
}

void CChunk_Block::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_CombinedWorldMatrix.m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CChunk_Block::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	const int count = (_int)m_Info.size();
	if (count <= 0) {
		return S_OK;
	}

	vector<INSTANCEBLOCK> Instances(count);
	for (int i = 0; i < count; ++i)
	{
		Instances[i].vInstancePosition = XMFLOAT3(
			m_Info[i].BlockPos[0],
			m_Info[i].BlockPos[1],
			m_Info[i].BlockPos[2]);
		Instances[i].fInstanceTextureIndex = m_Info[i].BlockID;
	}
	if (FAILED(UpdateInstanceBuffer(Instances))) {
		return E_FAIL;
	}

	vector<_uint> strides;
	strides.push_back(sizeof(INSTANCEBLOCK));
	vector<_uint> offsets;
	offsets.push_back(0);
	vector<ID3D11Buffer*> buffers;
	buffers.push_back(m_pInstanceBuffer);

	if (FAILED(m_pVIBufferCom->Bind_Resources(0, 1, buffers, strides, offsets))) {
		return E_FAIL;
	}

	if (FAILED(m_pShaderCom->Begin(0))) {
		return E_FAIL;
	}

	m_pContext->DrawIndexedInstanced(36, count, 0, 0, 0); // 복사해서 count만큼 Gpu가 실행해줌

	return S_OK;
}

HRESULT CChunk_Block::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	DWORD dwEstimatedByte = {};
	if (!ReadFile(hFile, &dwEstimatedByte, sizeof(DWORD), &dwByte, nullptr)) {
		return E_FAIL;
	}
	_uint iSize = {};
	if (!ReadFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr)) {
		return E_FAIL;
	}
	m_Info.resize(iSize / sizeof(BLOCKINFO));
	if (!ReadFile(hFile, m_Info.data(), iSize, &dwByte, nullptr)) {
		return E_FAIL;
	}
	_float4x4 tempWorldMatrix = {};
	if (!ReadFile(hFile, &tempWorldMatrix, sizeof(_float4x4), &dwByte, nullptr)) {
		return E_FAIL;
	}
	m_pTransformCom->Set_WorldMatrix(tempWorldMatrix);
	return S_OK;
}


HRESULT CChunk_Block::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC DescTransfrom = {};
	DescTransfrom.fRadius = 300.f;
	DescTransfrom.fRotationPerSec = 0.f;
	DescTransfrom.fSpeedPerSec = 0.f;
	if (FAILED(__super::Ready_Components(&DescTransfrom))) {
		return E_FAIL;
	}
	/* Com_Texture */
	if (FAILED(Add_Component<CTexture>(g_iStaticLevel,
		&m_pTextureCom,
		m_pGameInstance->Find_Textures(TEXT("Block"))))) {
		return E_FAIL;
	}

	/* Com_VIBuffer_Cube */
	if (FAILED(Add_Component<CVIBuffer_Cube>(g_iStaticLevel,
		&m_pVIBufferCom))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>(g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(FX_CUBEMESH)))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CChunk_Block::Ready_InstancedMap()
{
	const int count = (_int)m_Info.size();
	if (count <= 0) {
		return S_OK;
	}
	vector<INSTANCEBLOCK> Instances(count);
	for (int i = 0; i < count; ++i)
	{
		Instances[i].vInstancePosition = XMFLOAT3(
			m_Info[i].BlockPos[0],
			m_Info[i].BlockPos[1],
			m_Info[i].BlockPos[2]);
		Instances[i].fInstanceTextureIndex = m_Info[i].BlockID;
	}
	m_InstanceCapacity = max((_uint)m_Info.size(), 1);

	D3D11_BUFFER_DESC desc{};
	desc.ByteWidth = sizeof(INSTANCEBLOCK) * m_InstanceCapacity;
	desc.Usage = D3D11_USAGE_DEFAULT;
	desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	desc.CPUAccessFlags = 0;
	D3D11_SUBRESOURCE_DATA SubResourceData = { };
	SubResourceData.pSysMem = Instances.data();

	if (FAILED(m_pDevice->CreateBuffer(&desc, &SubResourceData, &m_pInstanceBuffer))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT CChunk_Block::Bind_ShaderResources()
{
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matWorld", &m_CombinedWorldMatrix))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matView", m_pGameInstance->Get_Transform_Float4x4(D3DTS::VIEW)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matProj", m_pGameInstance->Get_Transform_Float4x4(D3DTS::PROJ)))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResources(m_pShaderCom, "g_DiffuseTextureArray", 0, 1))) {
		return E_FAIL;
	}
	const LIGHT_DESC* pLightDesc = m_pGameInstance->Get_LightDesc(0);
	if (nullptr == pLightDesc)
		return E_FAIL;

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vLightDir", &pLightDesc->vDirection, sizeof(_float4)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_vLightDiffuse", &pLightDesc->vDiffuse, sizeof(_float4)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_vLightAmbient", &pLightDesc->vAmbient, sizeof(_float4)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_vLightSpecular", &pLightDesc->vSpecular, sizeof(_float4)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_vCamPosition", m_pGameInstance->Get_CamPosition(), sizeof(_float4)))) {
		return E_FAIL;
	}

	return S_OK;
}

CChunk_Block* CChunk_Block::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CChunk_Block* pInstance = new CChunk_Block(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CChunk_Block");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CChunk_Block::Clone(void* pArg, CGameObject* pOwner)
{
	CChunk_Block* pInstance = new CChunk_Block(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CChunk_Block");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CChunk_Block::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pInstanceBuffer);
	SAFE_RELEASE(m_pVIBufferCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pTextureCom);
}

void CChunk_Block::Describe_Entity()
{
}
 