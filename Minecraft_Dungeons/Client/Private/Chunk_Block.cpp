#include "pch.h"
#include "Chunk_Block.h"
#include "Chunk.h"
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
	m_pGameInstance->Add_RenderGroup(RENDER::SHADOW, this, *vPos, m_pTransformCom->Get_Radius());
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
	m_pGameInstance->Add_RenderGroup(RENDER::BLUR, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CChunk_Block::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	vector<_uint> strides;
	strides.push_back(sizeof(tagCHUNKBLOCK));
	vector<_uint> offsets;
	offsets.push_back(0);
	vector<ID3D11Buffer*> buffers;
	buffers.push_back(m_pBlocksBuffer);

	if (FAILED(m_pVIBufferCom->Bind_Resources(0, 1, buffers, strides, offsets))) {
		return E_FAIL;
	}

	if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_CUBE::DEFAULT)))) {
		return E_FAIL;
	}

	m_pContext->DrawIndexedInstanced(36, m_BlockCapacity, 0, 0, 0); // 복사해서 count만큼 Gpu가 실행해줌

	return S_OK;
}

HRESULT CChunk_Block::Render_Blur()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	vector<_uint> strides;
	strides.push_back(sizeof(tagCHUNKBLOCK));
	vector<_uint> offsets;
	offsets.push_back(0);
	vector<ID3D11Buffer*> buffers;
	buffers.push_back(m_pBlocksBuffer);

	if (FAILED(m_pVIBufferCom->Bind_Resources(0, 1, buffers, strides, offsets))) {
		return E_FAIL;
	}

	if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_CUBE::BLUR)))) {
		return E_FAIL;
	}

	m_pContext->DrawIndexedInstanced(36, m_BlockCapacity, 0, 0, 0); // 복사해서 count만큼 Gpu가 실행해줌

	return S_OK;
}

HRESULT CChunk_Block::Render_Shadow()
{
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matWorld", &m_CombinedWorldMatrix))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Bind_Shadow_Resource(m_pShaderCom, "g_matView", D3DTS::VIEW))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Bind_Shadow_Resource(m_pShaderCom, "g_matProj", D3DTS::PROJ))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}

	vector<_uint> strides;
	strides.push_back(sizeof(tagCHUNKBLOCK));
	vector<_uint> offsets;
	offsets.push_back(0);
	vector<ID3D11Buffer*> buffers;
	buffers.push_back(m_pBlocksBuffer);

	if (FAILED(m_pVIBufferCom->Bind_Resources(0, 1, buffers, strides, offsets))) {
		return E_FAIL;
	}

	if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_CUBE::SHADOW)))) {
		return E_FAIL;
	}

	m_pContext->DrawIndexedInstanced(36, m_BlockCapacity, 0, 0, 0); // 복사해서 count만큼 Gpu가 실행해줌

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
	Ready_BlockMap();
	return S_OK;
}


HRESULT CChunk_Block::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC DescTransfrom = {};
	DescTransfrom.fRadius = 3000.f;
	DescTransfrom.fRotationPerSec = 0.f;
	DescTransfrom.fSpeedPerSec = 0.f;
	if (FAILED(__super::Ready_Components(&DescTransfrom))) {
		return E_FAIL;
	}
	/* Com_Texture */
	if (FAILED(Add_Component<CTexture>("Main_CTexture", g_iStaticLevel,
		&m_pTextureCom,
		m_pGameInstance->Find_Textures(TEXT("Cube"))))) {
		return E_FAIL;
	}

	/* Com_VIBuffer_Cube */
	if (FAILED(Add_Component<CVIBuffer_Cube>("Main_CVIBuffer_Cube", g_iStaticLevel,
		&m_pVIBufferCom))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_CUBEMESH)))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CChunk_Block::Ready_BlockMap()
{
	if (0 != m_BlockCapacity) {
		return S_OK;
	}
	const _char* chunkid = static_cast<CChunk*>(m_pOwner)->Get_ChunkPath();
	LIGHT_DESC TorchLightDesc;
	TorchLightDesc.eType = LIGHT::POINT;
	TorchLightDesc.fRange = 3.f;
	TorchLightDesc.vDiffuse = _float4(0.2f, 0.2f, 0.2f, 1.f);
	TorchLightDesc.vAmbient = _float4(0.2f, 0.2f, 0.2f, 1.f);
	TorchLightDesc.vSpecular = _float4(1.f, 1.f, 1.f, 1.f);
	TorchLightDesc.vPosition;

	_int count = m_BlockCapacity = (_int)m_Info.size();
	vector<tagCHUNKBLOCK> Blocks(count);
	for (int i = 0; i < count; ++i)
	{
		Blocks[i].vBlockPosition = _float3(m_Info[i].BlockPos[0], m_Info[i].BlockPos[1], m_Info[i].BlockPos[2]);
		Blocks[i].fBlockTextureIndex = m_Info[i].BlockID;
		switch (Blocks[i].fBlockTextureIndex)
		{
		case 50:
		case 51:
			TorchLightDesc.vPosition = _float4(m_Info[i].BlockPos[0], m_Info[i].BlockPos[1], m_Info[i].BlockPos[2], 1.f);
			m_pGameInstance->On_Light(NEXT_LEVEL, CMyTools::ToWstring(chunkid) + to_wstring(i), TorchLightDesc);
		default:
			break;
		}
	}

	D3D11_BUFFER_DESC desc{};
	desc.ByteWidth = sizeof(tagCHUNKBLOCK) * m_BlockCapacity;
	desc.Usage = D3D11_USAGE_IMMUTABLE;
	desc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	desc.CPUAccessFlags = 0;
	D3D11_SUBRESOURCE_DATA SubResourceData = { };
	SubResourceData.pSysMem = Blocks.data();
	if (FAILED(m_pDevice->CreateBuffer(&desc, &SubResourceData, &m_pBlocksBuffer))) {
		return E_FAIL;
	}
	D3D_SET_OBJECT_NAME_A(m_pBlocksBuffer, "Chunk_Block_Buffer");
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
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResources(m_pShaderCom, "g_DiffuseTextureArray", 0, 1))) {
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

	SAFE_RELEASE(m_pBlocksBuffer);
	SAFE_RELEASE(m_pVIBufferCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pTextureCom);
}

void CChunk_Block::Describe_Entity()
{
}
 