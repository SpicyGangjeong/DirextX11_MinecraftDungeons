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
}

HRESULT CChunk_Terrain::Render()
{
	return S_OK;
}

HRESULT CChunk_Terrain::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	return S_OK;
}

HRESULT CChunk_Terrain::Picking(_float3& vOut)
{
	return m_pVIBufferCom->Picking(m_pTransformCom, vOut);
}

HRESULT CChunk_Terrain::Ready_Components(void* pArg)
{
	return S_OK;
}

HRESULT CChunk_Terrain::Bind_ShaderResources()
{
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

}

void CChunk_Terrain::Describe_Entity()
{
}
