#include "pch.h"
#include "Chunk_Terrain.h"

#include "GameInstance.h"

CChunk_Terrain::CChunk_Terrain(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPartObject{ pDevice, pContext }
{
}

CChunk_Terrain::CChunk_Terrain(const CChunk_Terrain& rhs)
	: CPartObject(rhs)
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
	CHUNKTERRAIN_DESC* pDesc = static_cast<CHUNKTERRAIN_DESC*>(pArg);
	m_pTransformCom->Set_State(STATE::POSITION, m_pTransformCom->Get_State(STATE::POSITION) + XMVectorSet(0.f, pDesc->fY, 0.f, 0.f));
	return S_OK;
}

void CChunk_Terrain::Priority_Update(_float fTimeDelta)
{
}

void CChunk_Terrain::Update(_float fTimeDelta)
{
	XMStoreFloat4x4(&m_CombinedWorldMatrix,
		XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr()));
}

void CChunk_Terrain::Late_Update(_float fTimeDelta)
{
	if (m_bRender) {
		_float4* vPos = (_float4*)(m_CombinedWorldMatrix.m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
	}
}

HRESULT CChunk_Terrain::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_NORTEX::TERRAIN))))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Bind_Resources()))
		return E_FAIL;

	if (FAILED(m_pVIBufferCom->Render()))
		return E_FAIL;

	return S_OK;
}

HRESULT CChunk_Terrain::SaveAsBinary(HANDLE hFile, DWORD& dwByte) {
	DWORD dwEstimatedByte = Get_ByteSize();
	WriteFile(hFile, &dwEstimatedByte, sizeof(DWORD), &dwByte, nullptr);
	WriteFile(hFile, m_pTransformCom->Get_WorldMatrixPtr(), sizeof(_float4x4), &dwByte, nullptr);
	return m_pVIBufferCom->SaveAsBinary(hFile, dwByte);
}

DWORD CChunk_Terrain::Get_ByteSize()
{
	return sizeof(_float4x4) + m_pVIBufferCom->Get_ByteSize();
}
HRESULT CChunk_Terrain::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	DWORD dwEstimatedByte = {};
	if (!ReadFile(hFile, &dwEstimatedByte, sizeof(DWORD), &dwByte, nullptr)) {
		return E_FAIL;
	}
	_float4x4 tempWorldMatrix = {};
	if (!ReadFile(hFile, &tempWorldMatrix, sizeof(_float4x4), &dwByte, nullptr)) {
		return E_FAIL;
	}
	m_pTransformCom->Set_WorldMatrix(tempWorldMatrix);
	DWORD iSize = {};
	if (!ReadFile(hFile, &iSize, sizeof(DWORD), &dwByte, nullptr)) {
		return E_FAIL;
	}
	vector<_ubyte> target = {};
	target.resize(iSize);
	if (!ReadFile(hFile, target.data(), iSize, &dwByte, nullptr)) {
		return E_FAIL;
	}
	_uint iSizeX = {};
	_uint iSizeY = {};
	_uint iSizeZ = {};
	if (!ReadFile(hFile, &iSizeX, sizeof(_uint), &dwByte, nullptr)) {
		return E_FAIL;
	}
	if (!ReadFile(hFile, &iSizeY, sizeof(_uint), &dwByte, nullptr)) {
		return E_FAIL;
	}
	if (!ReadFile(hFile, &iSizeZ, sizeof(_uint), &dwByte, nullptr)) {
		return E_FAIL;
	}
	CVIBuffer_ChunkTerrain::VIBuffer_ChunkTerrain_Desc Desc = { target, iSizeX, iSizeY, iSizeZ  };
	if (FAILED(Add_Component<CVIBuffer_ChunkTerrain>("CVIBuffer_ChunkTerrain", g_iStaticLevel,
		&m_pVIBufferCom, &Desc))) { 
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CChunk_Terrain::PickingNearest(_float3& vOut)
{
	struct cmp {
		bool operator()(pair<_float, _float3>& a, pair<_float, _float3>& b) {
			if (a.first == b.first) {
				return a.second.y < b.second.y;
			}
			else {
				return a.first > b.first;
			}
		}
	};

	_matrix matWorld = XMLoadFloat4x4(&m_CombinedWorldMatrix);
	list<_float3> vList = {};
	m_pVIBufferCom->Picking_list(&matWorld, vList);
	if (true == vList.empty()) {
		return E_FAIL;
	}
	_vector vCamPos = XMLoadFloat4(m_pGameInstance->Get_CamPosition());
	priority_queue<pair<_float, _float3>, vector<pair<_float, _float3>>, cmp> pq;
	for (auto& fPos : vList) {
		_vector vPos = XMLoadFloat3(&fPos);
		pq.emplace(XMVectorGetX(XMVector3LengthSq(vPos - vCamPos)), fPos);
	}
	vOut = pq.top().second;
	return S_OK;
}

void CChunk_Terrain::Set_ParentTransform(CTransform* pTransform)
{
	m_pParentTransformCom = pTransform;
	SAFE_ADDREF(m_pParentTransformCom);
}

HRESULT CChunk_Terrain::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC DescTransfrom = {};
	DescTransfrom.fRadius = 30.f;
	DescTransfrom.fRotationPerSec = 0.f;
	DescTransfrom.fSpeedPerSec = 0.f;
	if (FAILED(__super::Ready_Components(&DescTransfrom))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CTexture>("Main_CTexture", g_iStaticLevel,
		&m_pTextureCom,
		m_pGameInstance->Find_Textures(TEXT("Terrain"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_NORTEX)))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CChunk_Terrain::Bind_ShaderResources()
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
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_DiffuseTexture", 0))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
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

CChunk_Terrain* CChunk_Terrain::Clone(void* pArg, class CGameObject* pOwner)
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
}
