#include "pch.h"
#include "Chunk.h"
#include "Chunk_Block.h"
#include "Chunk_Terrain.h"
#include "VIBuffer_Cube.h"
#include "Marker.h"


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
	ID3D11RasterizerState* pRsOld = {};
	m_pContext->RSGetState(&pRsOld);
	m_pGameInstance->Set_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_NOCULL_WIREFRAME"));

	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Begin(0))) {
		return E_FAIL;
	}
	if (FAILED(m_pVIBufferCom->Bind_Resources())) {
		return E_FAIL;
	}
	if (FAILED(m_pVIBufferCom->Render())) {
		return E_FAIL;
	}

	m_pContext->RSSetState(pRsOld);
	SAFE_RELEASE(pRsOld);

	return S_OK;
}

void CChunk::Move(_fvector fvMovement)
{
	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(m_pTransformCom->Get_State(STATE::POSITION) + fvMovement, 1.f));

	m_pBlocks->Get_Component<CTransform>()->Set_State(STATE::POSITION, XMVectorSetW(m_pBlocks->Get_Component<CTransform>()->Get_State(STATE::POSITION) + fvMovement, 1.f));
	m_pTerrain_Walkable->Get_Component<CTransform>()->Set_State(STATE::POSITION, XMVectorSetW(m_pTerrain_Walkable->Get_Component<CTransform>()->Get_State(STATE::POSITION) + fvMovement, 1.f));
	m_pTerrain_Height->Get_Component<CTransform>()->Set_State(STATE::POSITION, XMVectorSetW(m_pTerrain_Height->Get_Component<CTransform>()->Get_State(STATE::POSITION) + fvMovement, 1.f));
	for (auto& pMarker : m_pMarkers) {
		pMarker->Get_Component<CTransform>()->Set_State(STATE::POSITION, XMVectorSetW(pMarker->Get_Component<CTransform>()->Get_State(STATE::POSITION) + fvMovement, 1.f));
	}
}

void CChunk::Rotate(_float fRadian)
{
	_fvector fvUp = XMVectorSet(0.f, 1.f, 0.f, 0.f);
	m_pTransformCom->Rotation(fvUp, fRadian);
	m_pBlocks->Get_Component<CTransform>()->Rotation(fvUp, fRadian);
	m_pTerrain_Walkable->Get_Component<CTransform>()->Rotation(fvUp, fRadian);
	m_pTerrain_Height->Get_Component<CTransform>()->Rotation(fvUp, fRadian);
}

HRESULT CChunk::IsPicked()
{
	_matrix WorldMatrix = XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr());
	pair<_float3*, _uint*> VTXIDXPair = m_pVIBufferCom->Get_VBPosition();
	_float3 vA = {};
	_float3 vB = {};
	_float3 vC = {};
	_float3 vHittedPosition = {};
	for (int i = 0; i < 36;) {
		XMStoreFloat3(&vA, XMVector3TransformCoord(XMLoadFloat3(&VTXIDXPair.first[VTXIDXPair.second[i++]]), WorldMatrix));
		XMStoreFloat3(&vB, XMVector3TransformCoord(XMLoadFloat3(&VTXIDXPair.first[VTXIDXPair.second[i++]]), WorldMatrix));
		XMStoreFloat3(&vC, XMVector3TransformCoord(XMLoadFloat3(&VTXIDXPair.first[VTXIDXPair.second[i++]]), WorldMatrix));
		if (m_pGameInstance->MousePicking_InWorldSapce(vA, vB, vC, vHittedPosition)) {
			return S_OK;
		}
	}
	return E_FAIL;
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

	CHUNK_DESC* pDesc = static_cast<CHUNK_DESC*>(pArg);
	m_pBlocks = pDesc->pBlocks;
	m_pTerrain_Walkable = pDesc->m_pTerrain_Walkable;
	m_pTerrain_Height = pDesc->m_pTerrain_Height;
	m_strPathWithID = pDesc->strPathWithID;
	SAFE_ADDREF(m_pBlocks);
	SAFE_ADDREF(m_pTerrain_Walkable);
	SAFE_ADDREF(m_pTerrain_Height);
	_vector fvMovement = XMLoadFloat4(&pDesc->vPosition);

	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(m_pTransformCom->Get_State(STATE::POSITION) + fvMovement, 1.f));
	m_pTransformCom->Set_Scale(pDesc->vScale);
	m_iWidthX = (_uint)pDesc->vScale.x;
	m_iWidthY = (_uint)pDesc->vScale.y;
	m_iWidthZ = (_uint)pDesc->vScale.z;

	fvMovement = XMVectorSubtract(fvMovement, XMVectorSet(pDesc->vScale.x * 0.5f, pDesc->vScale.y * 0.5f, pDesc->vScale.z * 0.5f, 0.f));

	m_pBlocks->Get_Component<CTransform>()->Set_State(STATE::POSITION, XMVectorSetW(m_pBlocks->Get_Component<CTransform>()->Get_State(STATE::POSITION) + fvMovement, 1.f));
	m_pTerrain_Walkable->Get_Component<CTransform>()->Set_State(STATE::POSITION, XMVectorSetW(m_pTerrain_Walkable->Get_Component<CTransform>()->Get_State(STATE::POSITION) + fvMovement, 1.f));
	m_pTerrain_Height->Get_Component<CTransform>()->Set_State(STATE::POSITION, XMVectorSetW(m_pTerrain_Height->Get_Component<CTransform>()->Get_State(STATE::POSITION) + fvMovement, 1.f));
	for (auto& pMarker : m_pMarkers) {
		pMarker->Get_Component<CTransform>()->Set_State(STATE::POSITION, XMVectorSetW(pMarker->Get_Component<CTransform>()->Get_State(STATE::POSITION) + fvMovement, 1.f));
	}

	return S_OK;
}

HRESULT CChunk::Ready_Components(void* pArg)
{
	__super::Ready_Components(pArg);


	if (FAILED(Add_Component<CVIBuffer_Cube>(g_iStaticLevel,
		&m_pVIBufferCom))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>(g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(FX_NORTEX)))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CChunk::Bind_ShaderResources()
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

	SAFE_RELEASE(m_pVIBufferCom);
	SAFE_RELEASE(m_pShaderCom);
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
	//GUI::SameLine(); if (GUI::ArrowButton("LookRight", ImGuiDir::ImGuiDir_Right)) {
	//	Rotate(XMConvertToRadians(0.f));
	//}
	//GUI::SameLine(); if (GUI::ArrowButton("LookUp", ImGuiDir::ImGuiDir_Up)) {
	//	Rotate(XMConvertToRadians(90.f));
	//}
	//GUI::SameLine(); if (GUI::ArrowButton("LookLeft", ImGuiDir::ImGuiDir_Left)) {
	//	Rotate(XMConvertToRadians(180.f));
	//}
	//GUI::SameLine(); if (GUI::ArrowButton("LookDown", ImGuiDir::ImGuiDir_Down)) {
	//	Rotate(XMConvertToRadians(270));
	//}
	if (GUI::DragFloat3("Position", newPos, 1.f, -200.f, 200.f)) {
		vPos.x -= newPos[0];
		vPos.y -= newPos[1];
		vPos.z -= newPos[2];
		Move(XMLoadFloat3(&vPos));
	}
}

