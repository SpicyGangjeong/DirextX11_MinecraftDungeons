#include "pch.h"
#include "Chunk.h"
#include "Chunk_Block.h"
#include "Chunk_Terrain.h"
#include "Chunk_Boundary.h"
#include "Marker.h"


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
	if (m_pGameInstance->Key_Down(DIK_F6)) {
		m_pBlocks->Toggle_Visible();
	}
	if (m_pGameInstance->Key_Down(DIK_F7)) {
		m_pTerrain_Height->Toggle_Visible();
	}
	if (m_pGameInstance->Key_Down(DIK_F8)) {
		m_pTerrain_Walkable->Toggle_Visible();
	}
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
}

void CChunk::Rotate(_float fRadian)
{
	m_pTransformCom->Rotation(XMVectorSet(0.f, 1.f, 0.f, 0.f), fRadian);
}

HRESULT CChunk::IsPicked()
{
	return m_pChunkBoundary->IsPicked();
}

HRESULT CChunk::GenerateProp(CMarker* pMarker, CMarker** pOut)
{
	CMarker* pTemplateMarker = static_cast<CMarker*>(pMarker);
	_float3 vHittedPosition = {};
	if (FAILED(m_pTerrain_Height->Picking(vHittedPosition))) {
		return E_FAIL;
	}
	*pOut = pTemplateMarker->CopyTemplateMarker(vHittedPosition);
	m_pMarkers.push_back(*pOut);
	return S_OK;
}

HRESULT CChunk::SaveAsBinary(HANDLE hFile, DWORD& dwByte)
{
	WriteFile(hFile, m_pTransformCom->Get_WorldMatrixPtr(), sizeof(_float4x4), &dwByte, nullptr);
	_uint iSize = (_uint)m_strPathWithID.length();
	WriteFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr);
	WriteFile(hFile, m_strPathWithID.data(), iSize, &dwByte, nullptr);
	if (FAILED(m_pBlocks->SaveAsBinary(hFile, dwByte))) {
		return E_FAIL;
	}
	if (FAILED(m_pTerrain_Walkable->SaveAsBinary(hFile, dwByte))) {
		return E_FAIL;
	}
	if (FAILED(m_pTerrain_Height->SaveAsBinary(hFile, dwByte))) {
		return E_FAIL;
	}
	if (FAILED(m_pChunkBoundary->SaveAsBinary(hFile, dwByte))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CChunk::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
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
	if (FAILED(m_pChunkBoundary->LoadAsBinary(hFile, dwByte))) {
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
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_PartObject(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CChunk::Ready_Components(void* pArg)
{
	return S_OK;
}

HRESULT CChunk::Ready_PartObject(void* pArg)
{
	CHUNK_DESC* pDesc = static_cast<CHUNK_DESC*>(pArg);
	m_pBlocks = pDesc->pBlocks;
	m_pTerrain_Walkable = pDesc->m_pTerrain_Walkable;
	m_pTerrain_Height = pDesc->m_pTerrain_Height;
	m_strPathWithID = pDesc->strPathWithID;
	{
		m_pBlocks->Set_ParentTransform(m_pTransformCom);
		m_PartObjects.emplace("Blocks", m_pBlocks);
		SAFE_ADDREF(m_pBlocks);
		m_pTerrain_Walkable->Set_ParentTransform(m_pTransformCom);
		m_PartObjects.emplace("Walkable", m_pTerrain_Walkable);
		SAFE_ADDREF(m_pTerrain_Walkable);
		m_pTerrain_Height->Set_ParentTransform(m_pTransformCom);
		m_PartObjects.emplace("Height", m_pTerrain_Height);
		SAFE_ADDREF(m_pTerrain_Height);
	}
	{
		CChunk_Boundary::CHUNKVIBUFFER_DESC Desc{};
		Desc.pParentTransform = m_pTransformCom;
		Desc.m_iWidthX = (_uint)pDesc->vScale.x;
		Desc.m_iWidthY = (_uint)pDesc->vScale.y;
		Desc.m_iWidthZ = (_uint)pDesc->vScale.z;

		/* Part_Body */
		if (FAILED(Add_PartObject<CChunk_Boundary>("Boundary", g_iStaticLevel, &m_pChunkBoundary, &Desc))) {
			return E_FAIL;
		}
	}
	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(m_pTransformCom->Get_State(STATE::POSITION) + XMLoadFloat4(&pDesc->vPosition), 1.f));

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

	SAFE_RELEASE(m_pChunkBoundary);
	SAFE_RELEASE(m_pBlocks);
	SAFE_RELEASE(m_pTerrain_Walkable);
	SAFE_RELEASE(m_pTerrain_Height);
}

void CChunk::Describe_Entity()
{
	_float3 vPos = {};
	XMStoreFloat3(&vPos, m_pTransformCom->Get_State(STATE::POSITION));
	float newPos[3] = { vPos.x, vPos.y, vPos.z };
	GUI::Text(m_strPathWithID.c_str());
	GUI::SameLine(); if (GUI::ArrowButton("LookRight", ImGuiDir::ImGuiDir_Right)) {
		Rotate(XMConvertToRadians(0.f));
	}
	GUI::SameLine(); if (GUI::ArrowButton("LookUp", ImGuiDir::ImGuiDir_Up)) {
		Rotate(XMConvertToRadians(90.f));
	}
	GUI::SameLine(); if (GUI::ArrowButton("LookLeft", ImGuiDir::ImGuiDir_Left)) {
		Rotate(XMConvertToRadians(180.f));
	}
	GUI::SameLine(); if (GUI::ArrowButton("LookDown", ImGuiDir::ImGuiDir_Down)) {
		Rotate(XMConvertToRadians(270));
	}
	if (GUI::DragFloat3("Position", newPos, 1.f, -400.f, 400.f)) {
		vPos.x = newPos[0];
		vPos.y = newPos[1];
		vPos.z = newPos[2];
		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSet(vPos.x, vPos.y, vPos.z, 1.f));
	}
}

