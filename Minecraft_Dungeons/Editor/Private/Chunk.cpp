#include "pch.h"
#include "Chunk.h"
#include "Chunk_Block.h"
#include "Chunk_Terrain.h"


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
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this);
}

HRESULT CChunk::Render()
{
	return S_OK;
}

void CChunk::Move(_fvector fvMovement)
{
	m_pTransformCom->Move(fvMovement);
	m_pBlocks->Get_Component<CTransform>()->Move(fvMovement);
	m_pTerrain->Get_Component<CTransform>()->Move(fvMovement);
}


HRESULT CChunk::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CChunk::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}


	CHUNK_DESC* pDesc = static_cast<CHUNK_DESC*>(pArg);
	m_pBlocks = pDesc->pBlocks;
	m_pTerrain = pDesc->pTerrain;
	m_strPathWithID = pDesc->m_strPathWithID;
	SAFE_ADDREF(m_pBlocks);
	SAFE_ADDREF(m_pTerrain);
	_fvector fvMovement = XMLoadFloat4(&pDesc->vPosition);
	m_pTransformCom->Move(fvMovement);
	m_pBlocks->Get_Component<CTransform>()->Move(fvMovement);
	m_pTerrain->Get_Component<CTransform>()->Move(fvMovement);

	return S_OK;
}

HRESULT CChunk::Ready_Components(void* pArg)
{
	__super::Ready_Components(pArg);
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

	SAFE_RELEASE(m_pBlocks);
	SAFE_RELEASE(m_pTerrain);
}

void CChunk::Describe_Entity()
{
}

