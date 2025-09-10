#include "pch.h"
#include "Chunk.h"
#include "Chunk_Block.h"
#include "Chunk_Terrain.h"
#include "VIBuffer_Cube.h"


CChunk::CChunk(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CContainerObject(pDevice, pContext)
{
}

CChunk::CChunk(const CChunk& rhs)
	: CContainerObject(rhs)
{
}

void CChunk::Priority_Update(_float fTimeDelta)
{
	__super::Priority_Update(fTimeDelta);
}

void CChunk::Update(_float fTimeDelta)
{
	__super::Update(fTimeDelta);
}

void CChunk::Late_Update(_float fTimeDelta)
{
	__super::Late_Update(fTimeDelta);
}

HRESULT CChunk::Render()
{
	return S_OK;
}

void CChunk::Move(_fvector fvMovement)
{
	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(m_pTransformCom->Get_State(STATE::POSITION) + fvMovement, 1.f));

	m_pBlocks->Get_Component<CTransform>()->Set_State(STATE::POSITION, XMVectorSetW(m_pBlocks->Get_Component<CTransform>()->Get_State(STATE::POSITION) + fvMovement, 1.f));
	m_pTerrain_Walkable->Get_Component<CTransform>()->Set_State(STATE::POSITION, XMVectorSetW(m_pTerrain_Walkable->Get_Component<CTransform>()->Get_State(STATE::POSITION) + fvMovement, 1.f));
	m_pTerrain_Height->Get_Component<CTransform>()->Set_State(STATE::POSITION, XMVectorSetW(m_pTerrain_Height->Get_Component<CTransform>()->Get_State(STATE::POSITION) + fvMovement, 1.f));

}
void CChunk::Rotate(_float fRadian)
{
	_fvector fvUp = XMVectorSet(0.f, 1.f, 0.f, 0.f);
	m_pTransformCom->Rotation(fvUp, fRadian);
	m_pBlocks->Get_Component<CTransform>()->Rotation(fvUp, fRadian);
	m_pTerrain_Walkable->Get_Component<CTransform>()->Rotation(fvUp, fRadian);
	m_pTerrain_Height->Get_Component<CTransform>()->Rotation(fvUp, fRadian);
}


HRESULT CChunk::LoadPartObjectsAsBinary(HANDLE hFile, DWORD& dwByte)
{
	_float4x4 TempWorldMatrix = {};
	if (!ReadFile(hFile, &TempWorldMatrix, sizeof(_float4x4), &dwByte, nullptr)) {
		return E_FAIL;
	}
	m_pTransformCom->Set_WorldMatrix(TempWorldMatrix);
	_uint iSize = {};
	if (!ReadFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr)) {
		return E_FAIL;
	}
	m_strPathWithID.resize(iSize);
	if (!ReadFile(hFile, (void*)m_strPathWithID.data(), iSize, &dwByte, nullptr)) {
		return E_FAIL;
	}
	if (FAILED(m_pBlocks->LoadAsBinary(hFile, dwByte))) {
		return E_FAIL;
	}
	if (FAILED(m_pTerrain_Walkable->LoadAsBinary(hFile, dwByte))) {
		return E_FAIL;
	}
	if (FAILED(m_pTerrain_Height->LoadAsBinary(hFile, dwByte))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CChunk::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CChunk::Initialize(void* pArg)
{
	CTransform::TRANSFORM_DESC Desc{};
	Desc.fRotationPerSec = XMConvertToRadians(180.0f);
	Desc.fSpeedPerSec = 10.f;

	if (FAILED(__super::Initialize(&Desc))) {
		return E_FAIL;
	}
	CPartObject::PARTOBJECT_DESC partDesc = {};
	partDesc.pParentTransform = m_pTransformCom;

	if (FAILED(Add_PartObject<CChunk_Terrain>("Walkable", g_iStaticLevel,
		&m_pTerrain_Walkable, &partDesc))) {
		return E_FAIL;
	}
	if (FAILED(Add_PartObject<CChunk_Terrain>("Height", g_iStaticLevel,
		&m_pTerrain_Height, &partDesc))) {
		return E_FAIL;
	}
	if (FAILED(Add_PartObject<CChunk_Block>("Block", g_iStaticLevel,
		&m_pBlocks, &partDesc))) {
		return E_FAIL;
	}
	CChunk::CHUNK_DESC* pDesc = static_cast<CHUNK_DESC*>(pArg);
	LoadPartObjectsAsBinary(pDesc->hFile, *pDesc->dwByte);
	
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

	SAFE_RELEASE(m_pBlocks);
	SAFE_RELEASE(m_pTerrain_Height);
	SAFE_RELEASE(m_pTerrain_Walkable);
}

void CChunk::Describe_Entity()
{
}

