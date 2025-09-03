#include "pch.h"
#include "Chunk.h"
#include "Chunk_Block.h"
#include "Chunk_Terrain.h"
#include "VIBuffer_Cube.h"


CChunk::CChunk(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject(pDevice, pContext)
{
}

CChunk::CChunk(const CChunk& rhs)
	: CGameObject(rhs)
{
}

void CChunk::Priority_Update(_float fTimeDelta)
{
}

void CChunk::Update(_float fTimeDelta)
{
}

void CChunk::Late_Update(_float fTimeDelta)
{
}

HRESULT CChunk::Render()
{
	return S_OK;
}

void CChunk::Move(_fvector fvMovement)
{
}

void CChunk::Rotate(_float fRadian)
{
}

HRESULT CChunk::IsPicked()
{
	return E_FAIL;
}

HRESULT CChunk::GenerateProp(CMarker* pMarker, CMarker** pOut)
{
	return S_OK;
}

HRESULT CChunk::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	return S_OK;
}

HRESULT CChunk::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CChunk::Initialize(void* pArg)
{
	return S_OK;
}

HRESULT CChunk::Ready_Components(void* pArg)
{
	return S_OK;
}

HRESULT CChunk::Bind_ShaderResources()
{
	return S_OK;
}

CChunk* CChunk::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CChunk* pInstance = new CChunk(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CChunk");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CGameObject* CChunk::Clone(void* pArg, CGameObject* pOwner)
{
	CChunk* pInstance = new CChunk(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CChunk");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CChunk::Free()
{
	__super::Free();

}

void CChunk::Describe_Entity()
{
}

