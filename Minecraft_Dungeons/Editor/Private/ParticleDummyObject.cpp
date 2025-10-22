#include "pch.h"
#include "ParticleDummyObject.h"
#include "GameInstance.h"

CParticleDummyObject::CParticleDummyObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CGameObject(pDevice, pContext)
{

}
CParticleDummyObject::CParticleDummyObject(const CParticleDummyObject& rhs)
	:CGameObject(rhs)
{

}

void CParticleDummyObject::Priority_Update(_float fTimeDelta)
{

}
void CParticleDummyObject::Update(_float fTimeDelta)
{
	if (nullptr != m_Desc.Info.pVB && nullptr != m_Desc.Info.pVBInstance) {
		switch (m_iSelectedFunc)
		{
		case 0:
			Drop(fTimeDelta);
			break;
		case 1:
			Spread(fTimeDelta);
			break;
		case 2:
			Throw(fTimeDelta);
			break;
		default:
			break;
		}
	}
}
void CParticleDummyObject::Late_Update(_float fTimeDelta)
{
	if (nullptr != m_pDiffuseSRV && nullptr != m_pMaskingSRV && nullptr != m_pDisolvingSRV) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		Compute_Depth();
		m_pGameInstance->Add_RenderGroup(RENDER::BLEND, this, *vPos, m_pTransformCom->Get_Radius());
	}
}
HRESULT CParticleDummyObject::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	m_pShaderCom->Begin(0);

	Bind_Resources();

	Render_Instance();

	return S_OK;
}

HRESULT CParticleDummyObject::SaveAsBinary(HANDLE hFile, DWORD& dwByte)
{
	PARTICLE_DESC Desc = m_Desc;
	PARTICLE_RESOURCES_PATHS Paths = m_Paths;
	{
		Desc.Info.pVertexPositions = nullptr;
		Desc.Info.pInstanceVertices = nullptr;
		Desc.Info.pSpeeds = nullptr;
		Desc.Info.pVB = nullptr;
		Desc.Info.pVBInstance = nullptr;
	}
	WriteFile(hFile, &Desc, sizeof(PARTICLE_DESC), &dwByte, nullptr);
	WriteFile(hFile, &Paths, sizeof(PARTICLE_RESOURCES_PATHS), &dwByte, nullptr);
	return S_OK;
}
HRESULT CParticleDummyObject::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	if (!ReadFile(hFile, &m_Desc, sizeof(PARTICLE_DESC), &dwByte, nullptr)) {
		return E_FAIL;
	}
	if (!ReadFile(hFile, &m_Paths, sizeof PARTICLE_RESOURCES_PATHS, &dwByte, nullptr)) {
		return E_FAIL;
	}

	m_pGameInstance->Load_SRV(m_Paths.szDiffuseTexturePath, &m_pDiffuseSRV);
	m_pGameInstance->Load_SRV(m_Paths.szMaskingTexturePath, &m_pMaskingSRV);
	m_pGameInstance->Load_SRV(m_Paths.szDisolvingTexturePath, &m_pDisolvingSRV);
	{
		m_iNumInstance = m_Desc.Info.iNumInstance;
		m_vSize = m_Desc.Info.vSize;
		m_vCenter = m_Desc.Info.vCenter;
		m_vRange = m_Desc.Info.vRange;
		m_vPivot = m_Desc.Info.vPivot;
		m_vLifeTime = m_Desc.Info.vLifeTime;
		m_vSpeed = m_Desc.Info.vSpeed;
		m_bIsLoop = m_Desc.Info.isLoop;
	}
	Initialize_VIBuffer();

	return S_OK;
}
HRESULT CParticleDummyObject::Initialize_Prototype()
{
	return S_OK;
}
HRESULT CParticleDummyObject::Initialize(void* pArg)
{
	Initialize_DummyInfo();
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}
void CParticleDummyObject::Initialize_VIBuffer()
{
	{
		Safe_Delete_Array(m_Desc.Info.pVertexPositions);
		Safe_Delete_Array(m_Desc.Info.pInstanceVertices);
		Safe_Delete_Array(m_Desc.Info.pSpeeds);
		SAFE_RELEASE(m_Desc.Info.pVB);
		SAFE_RELEASE(m_Desc.Info.pVBInstance);
	}

	m_Desc.Info.iNumVertexBuffers = 2;
	m_Desc.Info.iNumVertices = 1;
	m_Desc.Info.iVertexStride = sizeof(VTXPOS);

	m_Desc.Info.ePrimitive = D3D_PRIMITIVE_TOPOLOGY_POINTLIST;

#pragma region VERTEX_BUFFER
	D3D11_BUFFER_DESC		VBDesc{};
	VBDesc.ByteWidth = m_Desc.Info.iVertexStride * m_Desc.Info.iNumVertices;
	VBDesc.Usage = D3D11_USAGE_DEFAULT;
	VBDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	VBDesc.StructureByteStride = m_Desc.Info.iVertexStride;
	VBDesc.CPUAccessFlags = 0;
	VBDesc.MiscFlags = 0;

	VTXPOS* pVertices = new VTXPOS[m_Desc.Info.iNumVertices];
	ZeroMemory(pVertices, sizeof(VTXPOS) * m_Desc.Info.iNumVertices);

	m_Desc.Info.pVertexPositions = new _float3[m_Desc.Info.iNumVertices];
	ZeroMemory(m_Desc.Info.pVertexPositions, sizeof(_float3) * m_Desc.Info.iNumVertices);

	m_Desc.Info.pVertexPositions[0] = pVertices[0].vPosition = _float3(0.0f, 0.0f, 0.f);

	D3D11_SUBRESOURCE_DATA	InitialVBData{};
	InitialVBData.pSysMem = pVertices;

	if (FAILED(m_pDevice->CreateBuffer(&VBDesc, &InitialVBData, &m_Desc.Info.pVB))) {
		assert(false);
	}

	Safe_Delete_Array(pVertices);

#pragma endregion

#pragma region INSTANCE_BUFFER
	m_Desc.Info.vPivot = m_vPivot;
	m_Desc.Info.isLoop = m_bIsLoop;
	m_Desc.Info.iNumInstance = m_iNumInstance;
	m_Desc.Info.iInstanceStride = sizeof(VTX_INSTANCE_PARTICLE);
	m_Desc.Info.iNumIndexPerInstance = 6;

	m_Desc.Info.InstanceBufferDesc.ByteWidth = m_Desc.Info.iInstanceStride * m_iNumInstance;
	m_Desc.Info.InstanceBufferDesc.Usage = D3D11_USAGE_DYNAMIC;
	m_Desc.Info.InstanceBufferDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;
	m_Desc.Info.InstanceBufferDesc.StructureByteStride = m_Desc.Info.iInstanceStride;
	m_Desc.Info.InstanceBufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	m_Desc.Info.InstanceBufferDesc.MiscFlags = 0;

	m_Desc.Info.pInstanceVertices = new VTX_INSTANCE_PARTICLE[m_Desc.Info.iNumInstance];
	ZeroMemory(m_Desc.Info.pInstanceVertices, sizeof(VTX_INSTANCE_PARTICLE) * m_Desc.Info.iNumInstance);

	m_Desc.Info.pSpeeds = new _float[m_Desc.Info.iNumInstance];
	ZeroMemory(m_Desc.Info.pSpeeds, sizeof(_float) * m_Desc.Info.iNumInstance);

	m_Desc.Info.vSize = m_vSize;
	m_Desc.Info.vCenter = m_vCenter;
	m_Desc.Info.vRange = m_vRange;
	m_Desc.Info.vLifeTime = m_vLifeTime;
	m_Desc.Info.vSpeed = m_vSpeed;

	for (size_t i = 0; i < m_Desc.Info.iNumInstance; i++)
	{
		_float			fScale = m_pGameInstance->Random_Float(m_Desc.Info.vSize.x, m_Desc.Info.vSize.y);

		m_Desc.Info.pInstanceVertices[i].vRight = _float4(fScale, 0.f, 0.f, 0.f);
		m_Desc.Info.pInstanceVertices[i].vUp = _float4(0.f, fScale, 0.f, 0.f);
		m_Desc.Info.pInstanceVertices[i].vLook = _float4(0.f, 0.f, fScale, 0.f);
		m_Desc.Info.pInstanceVertices[i].vTranslation = _float4(
			m_pGameInstance->Random_Float(m_Desc.Info.vCenter.x - m_Desc.Info.vRange.x * 0.5f, m_Desc.Info.vCenter.x + m_Desc.Info.vRange.x * 0.5f),
			m_pGameInstance->Random_Float(m_Desc.Info.vCenter.y - m_Desc.Info.vRange.y * 0.5f, m_Desc.Info.vCenter.y + m_Desc.Info.vRange.y * 0.5f),
			m_pGameInstance->Random_Float(m_Desc.Info.vCenter.z - m_Desc.Info.vRange.z * 0.5f, m_Desc.Info.vCenter.z + m_Desc.Info.vRange.z * 0.5f),
			1.f);

		m_Desc.Info.pInstanceVertices[i].vLifeTime = _float2(0.0f, m_pGameInstance->Random_Float(m_Desc.Info.vLifeTime.x, m_Desc.Info.vLifeTime.y));



		m_Desc.Info.pSpeeds[i] = m_pGameInstance->Random_Float(m_Desc.Info.vSpeed.x, m_Desc.Info.vSpeed.y);
	}

	m_Desc.Info.InstanceInitialDesc.pSysMem = m_Desc.Info.pInstanceVertices;

#pragma endregion

	{
		if (FAILED(m_pDevice->CreateBuffer(&m_Desc.Info.InstanceBufferDesc, &m_Desc.Info.InstanceInitialDesc, &m_Desc.Info.pVBInstance))) {
			assert(false);
		}
	}

}
void CParticleDummyObject::Initialize_DummyInfo()
{
	m_iNumInstance = m_Desc.Info.iNumInstance = 50;
	m_vSize = m_Desc.Info.vSize = { 1.f, 2.f };
	m_vCenter = m_Desc.Info.vCenter = { 0.f, 0.f, 0.f };
	m_vRange = m_Desc.Info.vRange = { 1.f, 1.f, 1.f };
	m_vPivot = m_Desc.Info.vPivot = { 0.f, 1.f, 0.f };
	m_vLifeTime = m_Desc.Info.vLifeTime = { 0.5f, 2.f };
	m_vSpeed = m_Desc.Info.vSpeed = { 0.5f, 2.f };
	m_bIsLoop = m_Desc.Info.isLoop = { true };
}
HRESULT CParticleDummyObject::Bind_ShaderResources()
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
	if (FAILED(m_pShaderCom->Bind_SRV("g_DiffuseTexture", m_pDiffuseSRV))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_SRV("g_MaskingTexture", m_pMaskingSRV))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_SRV("g_DisolveTexture", m_pDisolvingSRV))) {
		return E_FAIL;
	}
	//if (FAILED(m_pDiffuseTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", m_iSelectedDiffuseTextureIndex))){
	//	return E_FAIL;
	//}
	//if (FAILED(m_pMaskingTextureCom->Bind_ShaderResource(m_pShaderCom, "g_MaskingTexture", m_iSelectedMaskingTextureIndex))){
	//	return E_FAIL;
	//}
	//if (FAILED(m_pDisolvingTextureCom->Bind_ShaderResource(m_pShaderCom, "g_DisolveTexture", m_iSelectedDisolveTextureIndex))){
	//	return E_FAIL;
	//}

	if (FAILED(m_pShaderCom->Bind_RawValue("g_vCamPosition", m_pGameInstance->Get_CamPosition(), sizeof(_float3)))){
		return E_FAIL;
	}

	return S_OK;
}
HRESULT CParticleDummyObject::Ready_Components(void* pArg)
{
	{
		CTransform::TRANSFORM_DESC Desc{};
		Desc.fRadius = 100.f;
		Desc.fRotationPerSec = XMConvertToRadians(60.f);
		Desc.fSpeedPerSec = 10.f;
		if (FAILED(__super::Ready_Components(pArg))) {
			return E_FAIL;
		}
	}
	{
		/* Com_Shader */
		if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel, &m_pShaderCom,
			m_pGameInstance->Find_Shader_Effects(FX_PARTICLE)))) {
			return E_FAIL;
		}
	}
	//{
	//	/* Main_CTexture */
	//	if (FAILED(Add_Component<CTexture>("Main_CTexture", g_iStaticLevel, &m_pDiffuseTextureCom,
	//		m_pGameInstance->Find_Textures(TEXT("Paricle_Sprites_Diffuses"))))) {
	//		return E_FAIL;
	//	}
	//}
	//{
	//	/* Sub_CTexture */
	//	if (FAILED(Add_Component<CTexture>("Sub_CTexture", g_iStaticLevel, &m_pMaskingTextureCom,
	//		m_pGameInstance->Find_Textures(TEXT("Paricle_Sprites_Maskings"))))) {
	//		return E_FAIL;
	//	}
	//}
	//{
	//	/* Sub_CTexture1 */
	//	if (FAILED(Add_Component<CTexture>("Sub_CTexture1", g_iStaticLevel, &m_pDisolvingTextureCom,
	//		m_pGameInstance->Find_Textures(TEXT("Paricle_Sprites_Disolving"))))) {
	//		return E_FAIL;
	//	}
	//}
	return S_OK;
}

HRESULT CParticleDummyObject::Bind_Resources()
{
	ID3D11Buffer* VertexBuffers[] = {
		   m_Desc.Info.pVB,
		   m_Desc.Info.pVBInstance,
	};

	_uint		VertexStrides[] = {
		m_Desc.Info.iVertexStride,
		m_Desc.Info.iInstanceStride,
	};

	_uint		Offsets[] = {
		0,
		0
	};

	m_pContext->IASetVertexBuffers(0, m_Desc.Info.iNumVertexBuffers, VertexBuffers, VertexStrides, Offsets);

	m_pContext->IASetPrimitiveTopology(m_Desc.Info.ePrimitive);

	return S_OK;
}

HRESULT CParticleDummyObject::Render_Instance()
{
	m_pContext->DrawInstanced(1, m_iNumInstance, 0, 0);

	return S_OK;
}

void CParticleDummyObject::Drop(_float fTimeDelta)
{
	D3D11_MAPPED_SUBRESOURCE		SubResource{};

	m_pContext->Map(m_Desc.Info.pVBInstance, 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &SubResource);

	VTX_INSTANCE_PARTICLE* pVertices = static_cast<VTX_INSTANCE_PARTICLE*>(SubResource.pData);

	for (size_t i = 0; i < m_iNumInstance; i++)
	{
		pVertices[i].vTranslation.y -= m_Desc.Info.pSpeeds[i] * fTimeDelta;
		pVertices[i].vLifeTime.x += fTimeDelta;

		if (true == m_Desc.Info.isLoop &&
			pVertices[i].vLifeTime.x >= pVertices[i].vLifeTime.y)
		{
			pVertices[i].vLifeTime.x = 0.f;
			pVertices[i].vTranslation = m_Desc.Info.pInstanceVertices[i].vTranslation;
		}
	}

	m_pContext->Unmap(m_Desc.Info.pVBInstance, 0);
}

void CParticleDummyObject::Spread(_float fTimeDelta)
{
	D3D11_MAPPED_SUBRESOURCE		SubResource{};

	m_pContext->Map(m_Desc.Info.pVBInstance, 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &SubResource);

	VTX_INSTANCE_PARTICLE* pVertices = static_cast<VTX_INSTANCE_PARTICLE*>(SubResource.pData);

	for (size_t i = 0; i < m_iNumInstance; i++)
	{
		_vector		vDir = XMVectorSetW(XMLoadFloat4(&pVertices[i].vTranslation) - XMLoadFloat3(&m_vPivot), 0.f);

		XMStoreFloat4(&pVertices[i].vTranslation, XMLoadFloat4(&pVertices[i].vTranslation) + XMVector3Normalize(vDir) * m_Desc.Info.pSpeeds[i] * fTimeDelta);

		pVertices[i].vLifeTime.x += fTimeDelta;

		if (true == m_Desc.Info.isLoop &&
			pVertices[i].vLifeTime.x >= pVertices[i].vLifeTime.y)
		{
			pVertices[i].vLifeTime.x = 0.f;
			pVertices[i].vTranslation = m_Desc.Info.pInstanceVertices[i].vTranslation;
		}
	}

	m_pContext->Unmap(m_Desc.Info.pVBInstance, 0);
}

void CParticleDummyObject::Throw(_float fTimeDelta)
{
	D3D11_MAPPED_SUBRESOURCE		SubResource{};

	m_pContext->Map(m_Desc.Info.pVBInstance, 0, D3D11_MAP_WRITE_NO_OVERWRITE, 0, &SubResource);

	VTX_INSTANCE_PARTICLE* pVertices = static_cast<VTX_INSTANCE_PARTICLE*>(SubResource.pData);

	for (size_t i = 0; i < m_iNumInstance; i++)
	{
		_vector		vDir = XMVectorSetW(XMLoadFloat4(&m_Desc.Info.pInstanceVertices[i].vTranslation) - XMLoadFloat3(&m_vPivot), 0.f);

		XMStoreFloat4(&pVertices[i].vTranslation, XMLoadFloat4(&pVertices[i].vTranslation) + XMVector3Normalize(vDir) * m_Desc.Info.pSpeeds[i] * fTimeDelta + XMVectorSet(0.f, -(pVertices[i].vLifeTime.x * GRAVITY * 0.01f), 0.f, 0.f));

		pVertices[i].vLifeTime.x += fTimeDelta;

		if (true == m_Desc.Info.isLoop &&
			pVertices[i].vLifeTime.x >= pVertices[i].vLifeTime.y)
		{
			pVertices[i].vLifeTime.x = 0.f;
			pVertices[i].vTranslation = m_Desc.Info.pInstanceVertices[i].vTranslation;
		}
	}

	m_pContext->Unmap(m_Desc.Info.pVBInstance, 0);
}

_int* CParticleDummyObject::Get_ShaderPassIndex()
{
	return &m_iSelectedShaderPassIndex;
}

void CParticleDummyObject::Set_DiffuseTexturePath(const _char* const szTexturePath, ID3D11ShaderResourceView* pDiffuseSRV)
{
	SAFE_RELEASE(m_pDiffuseSRV);
	strcpy_s(m_Paths.szDiffuseTexturePath, sizeof(_char) * MAX_PATH, szTexturePath);
	m_pDiffuseSRV = pDiffuseSRV;
	SAFE_ADDREF(m_pDiffuseSRV);
}

void CParticleDummyObject::Set_MaskingTexturePath(const _char* const szTexturePath, ID3D11ShaderResourceView* pMaskingSRV)
{
	SAFE_RELEASE(m_pMaskingSRV);
	strcpy_s(m_Paths.szMaskingTexturePath, sizeof(_char) * MAX_PATH, szTexturePath);
	m_pMaskingSRV = pMaskingSRV;
	SAFE_ADDREF(m_pMaskingSRV);
}

void CParticleDummyObject::Set_DisolvingTexturePath(const _char* const szTexturePath, ID3D11ShaderResourceView* pDisolvingSRV)
{
	SAFE_RELEASE(m_pDisolvingSRV);
	strcpy_s(m_Paths.szDisolvingTexturePath, sizeof(_char) * MAX_PATH, szTexturePath);
	m_pDisolvingSRV = pDisolvingSRV;
	SAFE_ADDREF(m_pDisolvingSRV);
}

CParticleDummyObject* CParticleDummyObject::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CParticleDummyObject* pInstance = new CParticleDummyObject(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CParticleDummyObject");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CParticleDummyObject* CParticleDummyObject::Clone(void* pArg, CGameObject* pOwner)
{
	CParticleDummyObject* pInstance = new CParticleDummyObject(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CParticleDummyObject");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CParticleDummyObject::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pDiffuseSRV);
	SAFE_RELEASE(m_pMaskingSRV);
	SAFE_RELEASE(m_pDisolvingSRV);
	{
		Safe_Delete_Array(m_Desc.Info.pVertexPositions);
		Safe_Delete_Array(m_Desc.Info.pInstanceVertices);
		Safe_Delete_Array(m_Desc.Info.pSpeeds);
		SAFE_RELEASE(m_Desc.Info.pVB);
		SAFE_RELEASE(m_Desc.Info.pVBInstance);
	}
}

void CParticleDummyObject::Describe_Entity()
{
	GUI::PushItemWidth(150.f);
	{
		if (GUI::Button("Regenerate")) {
			Initialize_VIBuffer();
		}
		GUI::ListBox("SelectedFunc", &m_iSelectedFunc, m_szFuncs, PARTICLE_FUNC_VARIATION);
		GUI::SliderInt("iNumInstance", &m_iNumInstance, 0, 50);
		GUI::DragFloat("Min<<vSize>>MAX", &m_vSize.x, 0.2f, 1.f, m_vSize.y); GUI::SameLine(); 
		GUI::DragFloat("##MAXSize", &m_vSize.y, 0.2f, m_vSize.x, 10.f);
		GUI::DragFloat3("vCenter", (_float*)&m_vCenter, 0.01f, -0.5f, 0.5f);
		GUI::DragFloat3("vRange", (_float*)&m_vRange, 0.02f, 1.f, 10.f);
		GUI::DragFloat3("vPivot", (_float*)&m_vPivot, 0.01f, -1.5f, 1.5f);
		GUI::DragFloat("Min<<vLifeTime>>MAX", &m_vLifeTime.x, 0.2f, 0.5f, m_vLifeTime.y); GUI::SameLine();
		GUI::DragFloat("##MAXLifeTime", &m_vLifeTime.y, 0.2f, m_vLifeTime.x, 10.f);
		GUI::DragFloat("Min<<vSpeed>>MAX", &m_vSpeed.x, 0.2f, 0.5f, m_vSpeed.y); GUI::SameLine();
		GUI::DragFloat("##MAXm_vSpeed", &m_vSpeed.y, 0.2f, m_vSpeed.x, 10.f);
		GUI::Text("%d", m_bIsLoop); GUI::SameLine();
		GUI::Checkbox("bIsLoop", &m_bIsLoop);
	}

	GUI::PopItemWidth();
}
