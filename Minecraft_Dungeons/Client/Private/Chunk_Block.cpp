#include "pch.h"
#include "Chunk_Block.h"

#include "GameInstance.h"


CChunk_Block::CChunk_Block(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CChunk_Block::CChunk_Block(const CChunk_Block& rhs)
	: CGameObject(rhs)
{
}

HRESULT CChunk_Block::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CChunk_Block::Initialize(void* pArg)
{
	return S_OK;
}

HRESULT CChunk_Block::CheckInstanceCapacity(_uint iNeed)
{
	return S_OK;
}

HRESULT CChunk_Block::UpdateInstanceBuffer(const vector<INSTANCEBLOCK>& data)
{
	return S_OK;
}

void CChunk_Block::Priority_Update(_float fTimeDelta)
{

}

void CChunk_Block::Update(_float fTimeDelta)
{
}

void CChunk_Block::Late_Update(_float fTimeDelta)
{
}

HRESULT CChunk_Block::Render()
{
	return S_OK;
}

HRESULT CChunk_Block::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	return S_OK;
}


HRESULT CChunk_Block::Ready_Components(void* pArg)
{
	return S_OK;
}

HRESULT CChunk_Block::Bind_ShaderResources()
{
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
}

void CChunk_Block::Describe_Entity()
{
}
