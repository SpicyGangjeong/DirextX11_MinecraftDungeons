#include "pch.h"
#include "Chunk_Terrain.h"

#include "GameInstance.h"

CChunk_Terrain::CChunk_Terrain(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CChunk_Terrain::CChunk_Terrain(const CChunk_Terrain& rhs)
	: CGameObject(rhs)
{
}

HRESULT CChunk_Terrain::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CChunk_Terrain::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

void CChunk_Terrain::Priority_Update(_float fTimeDelta)
{
}

void CChunk_Terrain::Update(_float fTimeDelta)
{

}

void CChunk_Terrain::Late_Update(_float fTimeDelta)
{

	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this);
}

HRESULT CChunk_Terrain::Render()
{
	ID3D11RasterizerState* pRsOld = {};
	m_pContext->RSGetState(&pRsOld);
	m_pGameInstance->Set_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_NOCULL_WIREFRAME"));

	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Begin(0)))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Resources()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	m_pContext->RSSetState(pRsOld);
	SAFE_RELEASE(pRsOld);

	return S_OK;
}

HRESULT CChunk_Terrain::SaveAsBinary(HANDLE hFile, DWORD& dwByte) {
	WriteFile(hFile, m_pTransformCom->Get_WorldMatrixPtr(), sizeof(_float4x4), &dwByte, nullptr);
	return m_pVIBufferCom->SaveAsBinary(hFile, dwByte);
}

HRESULT CChunk_Terrain::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	_float4x4 tempWorldMatrix = {};
	if (!ReadFile(hFile, &tempWorldMatrix, sizeof(_float4x4), &dwByte, nullptr)) {
		return E_FAIL;
	}
	m_pTransformCom->Set_WorldMatrix(&tempWorldMatrix);
	DWORD iSize = {};
	if (!ReadFile(hFile, &iSize, sizeof(DWORD), &dwByte, nullptr)) {
		return E_FAIL;
	}
	vector<_ubyte> target = {};
	target.resize(iSize);
	if (!ReadFile(hFile, target.data(), iSize, &dwByte, nullptr)) {
		return E_FAIL;
	}
	_point ptPos = {};
	if (!ReadFile(hFile, &ptPos.x, sizeof(LONG), &dwByte, nullptr)) {
		return E_FAIL;
	}
	if (!ReadFile(hFile, &ptPos.y, sizeof(LONG), &dwByte, nullptr)) {
		return E_FAIL;
	}
	CVIBuffer_ChunkTerrain::VIBuffer_ChunkTerrain_Desc Desc = { target, ptPos };
	if (FAILED(Add_Component<CVIBuffer_ChunkTerrain>(ENUM_CLASS(LEVEL::STATIC),
		&m_pVIBufferCom, &Desc))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CChunk_Terrain::Picking(_float3& vOut)
{
	return m_pVIBufferCom->Picking(m_pTransformCom, vOut);
}

HRESULT CChunk_Terrain::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CTexture>(ENUM_CLASS(LEVEL::STATIC),
		&m_pTextureCom,
		m_pGameInstance->Find_Textures(TEXT("Terrain"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>(ENUM_CLASS(LEVEL::STATIC),
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(FX_NORTEX)))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CChunk_Terrain::Bind_ShaderResources()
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
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0))) {
		return E_FAIL;
	}

	return S_OK;
}

CChunk_Terrain* CChunk_Terrain::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CChunk_Terrain* pInstance = new CChunk_Terrain(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CChunk_Terrain");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CChunk_Terrain::Clone(void* pArg, class CGameObject* pOwner)
{
	CChunk_Terrain* pInstance = new CChunk_Terrain(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CChunk_Terrain");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CChunk_Terrain::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pVIBufferCom);
	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CChunk_Terrain::Describe_Entity()
{
	GUI::Text("terr");
}
