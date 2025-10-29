#include "pch.h"
#include "EffectDummyObject.h"
#include "GameInstance.h"
#include "ParticleDummyObject.h"

CEffectDummyObject::CEffectDummyObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CGameObject(pDevice, pContext)
{

}
CEffectDummyObject::CEffectDummyObject(const CEffectDummyObject& rhs)
	:CGameObject(rhs),
	m_iClippingTextureIndex{ rhs.m_iClippingTextureIndex }
{

}

void CEffectDummyObject::Priority_Update(_float fTimeDelta)
{
	m_iClippingTextureIndex = m_pGameInstance->Get_FileNamesIndex(TEXT("Masking"), "00Masking.png");
}
void CEffectDummyObject::Update(_float fTimeDelta)
{
	m_Desc.fAccumulatedTime += fTimeDelta;
	if (m_Desc.fAccumulatedTime >= m_Desc.fMaximumTime) {
		if (false == m_Desc.bRepeat) {
			m_Desc.fAccumulatedTime = m_Desc.fMaximumTime;
			return;
		}
		else {
			RepeatEffect();
		}
	}
	ApplyDelta(fTimeDelta);

}
void CEffectDummyObject::Late_Update(_float fTimeDelta)
{
	if (nullptr != m_pDiffuseSRV && nullptr != m_pMaskingSRV && nullptr != m_pMesh) {
		_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
		Compute_Depth();
		m_pGameInstance->Add_RenderGroup(RENDER::BLEND, this, *vPos, m_pTransformCom->Get_Radius());
	}
}
HRESULT CEffectDummyObject::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_SRV("g_DiffuseTexture", m_pDiffuseSRV))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_SRV("g_MaskingTexture", m_pMaskingSRV))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Begin(m_Desc.iCurrentShaderPass))) {
		return E_FAIL;
	}
	if (FAILED(m_pMesh->Bind_Resources())) {
		return E_FAIL;
	}
	if (FAILED(m_pMesh->Render())) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CEffectDummyObject::SaveAsBinary(HANDLE hFile, DWORD& dwByte)
{
	WriteFile(hFile, &m_Desc, sizeof(EFFECT_INFO_DESC), &dwByte, nullptr);
	WriteFile(hFile, &m_Paths, sizeof(EFFECT_RESOURCES_PATHS), &dwByte, nullptr);
	if (nullptr == m_pMesh) {
		return E_FAIL;
	}
	//WriteFile(hFile, &m_DummyDesc, sizeof(DUMMYEFFECT_DESC), &dwByte, nullptr);
	//WriteFile(hFile, &m_Paths, sizeof(EFFECT_RESOURCES_PATHS), &dwByte, nullptr);
	if (nullptr == m_pMesh) {
		return E_FAIL;
	}
	return m_pMesh->SaveAsBinary(hFile, dwByte);
}
HRESULT CEffectDummyObject::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	if (!ReadFile(hFile, &m_Desc, sizeof(EFFECT_INFO_DESC), &dwByte, nullptr)) {
		return E_FAIL;
	}
	if (!ReadFile(hFile, &m_Paths, sizeof EFFECT_RESOURCES_PATHS, &dwByte, nullptr)) {
		return E_FAIL;
	}
	{
		m_pTransformCom->Set_WorldMatrix(XMLoadFloat4x4(&m_Desc.matInitialTransform));
		_vector vScale{}, vRotq{}, vTrans{}; _float4 vTempRotq{};
		XMMatrixDecompose(&vScale, &vRotq, &vTrans, m_pTransformCom->Get_XMWorldMatrix());
		XMStoreFloat3(&m_vScale, vScale);
		XMStoreFloat4(&vTempRotq, vRotq);
		m_vDegrees.x = atan2f(2.0f * (vTempRotq.w * vTempRotq.x + vTempRotq.y * vTempRotq.z), 1.0f - 2.0f * (vTempRotq.x * vTempRotq.x + vTempRotq.y * vTempRotq.y));
		m_vDegrees.y = asinf(2.0f * (vTempRotq.w * vTempRotq.y - vTempRotq.z * vTempRotq.x));
		m_vDegrees.z = atan2f(2.0f * (vTempRotq.w * vTempRotq.z + vTempRotq.x * vTempRotq.y), 1.0f - 2.0f * (vTempRotq.y * vTempRotq.y + vTempRotq.z * vTempRotq.z));
		m_vDegrees.x = XMConvertToDegrees(m_vDegrees.x);
		m_vDegrees.y = XMConvertToDegrees(m_vDegrees.y);
		m_vDegrees.z = XMConvertToDegrees(m_vDegrees.z);
		XMStoreFloat3(&m_vTranslation, vTrans);
	}
	m_pMesh = CMesh::Create(m_pDevice, m_pContext, hFile, dwByte);
	if (nullptr == m_pMesh) {
		return E_FAIL;
	}
	m_pGameInstance->Load_SRV(m_Paths.szDiffuseTexturePath, &m_pDiffuseSRV);
	m_pGameInstance->Load_SRV(m_Paths.szMaskingTexturePath, &m_pMaskingSRV);

//	{
//		ZeroMemory(&m_DummyDesc, sizeof(DUMMYEFFECT_DESC));
//		memcpy_s((&m_DummyDesc), sizeof(DUMMYEFFECT_DESC),
//			&m_Desc, sizeof(EFFECT_INFO_DESC));
////	enum class SHADER_PASS_MESH { DEFAULT, SHADOW, SKYBOX, ALPHABLEND, EFFECT_MASKING, EFFECT_DIFFUSE, EFFECT_MASKING_CULL, EFFECT_DIFFUSE_CULL, END };
////	enum class SHADER_PASS_MESH { DEFAULT, SHADOW, SKYBOX, ALPHABLEND, EFFECT_ALPHABLEND, EFFECT_BLEND, EFFECT_ALPHABLEND_CULL, EFFECT_BLEND_CULL, END };
//		switch (static_cast<SHADER_PASS_MESH>(m_DummyDesc.iCurrentShaderPass)) {
//		case SHADER_PASS_MESH::EFFECT_MASKING:
//			m_DummyDesc.iCurrentShaderPass = 4;
//			m_DummyDesc.bUVTargetDiffuse = false;
//			m_DummyDesc.bAdditiveDisolve = true;
//			break;
//		case SHADER_PASS_MESH::EFFECT_MASKING_CULL:
//			m_DummyDesc.iCurrentShaderPass = 6;
//			m_DummyDesc.bUVTargetDiffuse = false;
//			m_DummyDesc.bAdditiveDisolve = true;
//			break;
//		case SHADER_PASS_MESH::EFFECT_DIFFUSE:
//			m_DummyDesc.iCurrentShaderPass = 4;
//			m_DummyDesc.bUVTargetDiffuse = true;
//			m_DummyDesc.bAdditiveDisolve = true;
//			break;
//		case SHADER_PASS_MESH::EFFECT_DIFFUSE_CULL:
//			m_DummyDesc.iCurrentShaderPass = 6;
//			m_DummyDesc.bUVTargetDiffuse = true;
//			m_DummyDesc.bAdditiveDisolve = true;
//			break;
//		default:
//			break;
//		}
//	}

	return S_OK;
}
void CEffectDummyObject::Set_MeshPath(const _char* const szMeshPath, CMesh* pMesh)
{
	SAFE_RELEASE(m_pMesh);
	strcpy_s(m_Paths.szMeshPath, sizeof(_char) * MAX_PATH, szMeshPath);
	m_pMesh = pMesh;
	SAFE_ADDREF(m_pMesh);
}

_int* CEffectDummyObject::Get_ShaderPassIndex()
{
	return &m_Desc.iCurrentShaderPass;
}

void CEffectDummyObject::Set_DiffuseTexturePath(const _char* const szTexturePath, ID3D11ShaderResourceView* pDiffuseSRV)
{
	SAFE_RELEASE(m_pDiffuseSRV);
	strcpy_s(m_Paths.szDiffuseTexturePath, sizeof(_char) * MAX_PATH, szTexturePath);
	m_pDiffuseSRV = pDiffuseSRV;
	SAFE_ADDREF(m_pDiffuseSRV);
}

void CEffectDummyObject::Set_MaskingTexturePath(const _char* const szTexturePath, ID3D11ShaderResourceView* pMaskingSRV)
{
	SAFE_RELEASE(m_pMaskingSRV);
	strcpy_s(m_Paths.szMaskingTexturePath, sizeof(_char) * MAX_PATH, szTexturePath);
	m_pMaskingSRV = pMaskingSRV;
	SAFE_ADDREF(m_pMaskingSRV);
}

const _char* CEffectDummyObject::Get_MeshPath()
{
	return m_Paths.szMeshPath;
}

HRESULT CEffectDummyObject::Initialize_Prototype()
{
	return S_OK;
}
HRESULT CEffectDummyObject::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}
HRESULT CEffectDummyObject::Bind_ShaderResources()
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
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fTime", &m_Desc.fAccumulatedTime, sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fDeltaU", &m_Desc.fDeltaU, sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fDeltaV", &m_Desc.fDeltaV, sizeof(_float)))) {
		return E_FAIL;
	}

	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_ClippingTexture", m_iClippingTextureIndex))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_bUVTargetDiffuse", &m_Desc.bUVTargetDiffuse, sizeof(_bool)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_bAdditiveDisolve", &m_Desc.bAdditiveDisolve, sizeof(_bool)))) {
		return E_FAIL;
	}

	_float2 vClipBoxInfo = { 0.5f, 0.5f };
	if (FAILED(m_pShaderCom->Bind_RawValue("g_vClipBoxSize", &vClipBoxInfo, sizeof(_float2)))) {
		return E_FAIL;
	}
	vClipBoxInfo = { 0.f, 0.f };
	if (FAILED(m_pShaderCom->Bind_RawValue("g_vClipBoxLTPos", &vClipBoxInfo, sizeof(_float2)))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT CEffectDummyObject::Ready_Components(void* pArg)
{
	{
		CTransform::TRANSFORM_DESC Desc{};
		Desc.fRadius = 5.f;
		Desc.fRotationPerSec = XMConvertToRadians(60.f);
		Desc.fSpeedPerSec = 10.f;
		if (FAILED(__super::Ready_Components(pArg))) {
			return E_FAIL;
		}
	}
	{
		/* Com_Shader */
		if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel, &m_pShaderCom,
			m_pGameInstance->Find_Shader_Effects(FX_MESH)))) {
			return E_FAIL;
		}
	}
	{
		if (FAILED(Add_Component<CTexture>("Sub_ClippingTexture", g_iStaticLevel, &m_pTextureCom, 
			m_pGameInstance->Find_Textures(TEXT("Clipping"))))) {
			return E_FAIL;
		}
	}
	return S_OK;
}



void CEffectDummyObject::RepeatEffect()
{
	m_pTransformCom->Set_WorldMatrix(XMLoadFloat4x4(&m_Desc.matInitialTransform));
	m_Desc.fAccumulatedTime = 0.f;
}

void CEffectDummyObject::ApplyDelta(_float fDeltaTime)
{
	_matrix matCurrent = m_pTransformCom->Get_XMWorldMatrix();
	_vector vRight = m_pTransformCom->Get_State(STATE::RIGHT);
	_vector vUp = m_pTransformCom->Get_State(STATE::UP);
	_vector vLook = m_pTransformCom->Get_State(STATE::LOOK);
	_vector vScale{}, vRotq{}, vTrans{};
	XMMatrixDecompose(&vScale, &vRotq, &vTrans, matCurrent);

	vScale += XMLoadFloat3(&m_Desc.vDeltaScale) * fDeltaTime;
	vRotq = XMQuaternionNormalize(XMQuaternionMultiply(vRotq, XMQuaternionRotationRollPitchYawFromVector(fDeltaTime * XMLoadFloat3(&m_Desc.vDeltaRotation))));
	vTrans += (m_Desc.vDeltaTranslation.x * vRight + m_Desc.vDeltaTranslation.y * vUp + m_Desc.vDeltaTranslation.z * vLook) * fDeltaTime;

	matCurrent = XMMatrixScalingFromVector(vScale)* XMMatrixRotationQuaternion(vRotq) * XMMatrixTranslationFromVector(vTrans);
	m_pTransformCom->Set_WorldMatrix(matCurrent);
}

CEffectDummyObject* CEffectDummyObject::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectDummyObject* pInstance = new CEffectDummyObject(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectDummyObject");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CEffectDummyObject* CEffectDummyObject::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectDummyObject* pInstance = new CEffectDummyObject(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectDummyObject");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectDummyObject::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pMesh);
	SAFE_RELEASE(m_pDiffuseSRV);
	SAFE_RELEASE(m_pMaskingSRV);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pTextureCom);
}

void CEffectDummyObject::Describe_Entity()
{
	GUI::PushItemWidth(150.f);
	{
		GUI::Text(m_Paths.szMeshPath);
		GUI::Text(m_Paths.szDiffuseTexturePath);
		GUI::Text(m_Paths.szMaskingTexturePath);

		GUI::Checkbox("bRepeat", &m_Desc.bRepeat);
		GUI::Checkbox("bAdditiveDisolve", &m_Desc.bAdditiveDisolve);
		GUI::Checkbox("bUVTargetDiffuse", &m_Desc.bUVTargetDiffuse);
		GUI::DragFloat3("vPosition", reinterpret_cast<_float*>(&m_vTranslation), 1.f, 0.f, 0.f, "%.1f");
		GUI::DragFloat3("vDegrees", reinterpret_cast<_float*>(&m_vDegrees), 1.f, 0.f, 0.f, "%.1f");
		GUI::DragFloat3("vScale", reinterpret_cast<_float*>(&m_vScale), 0.2f, 0.2f, 0.f, "%.1f");

		if (GUI::Button("Modify_InitialTransform")) {
			XMStoreFloat4x4(&m_Desc.matInitialTransform,
				XMMatrixScaling(m_vScale.x, m_vScale.y, m_vScale.z) *
				XMMatrixRotationRollPitchYaw(XMConvertToRadians(m_vDegrees.x), XMConvertToRadians(m_vDegrees.y), XMConvertToRadians(m_vDegrees.z)) *
				XMMatrixTranslation(m_vTranslation.x, m_vTranslation.y, m_vTranslation.z)
			);
		}
		GUI::DragFloat("MaximumLifeTime", &m_Desc.fMaximumTime, 0.01f, 0.f, 4.f);
		GUI::DragFloat("DeltaU", &m_Desc.fDeltaU, 0.01f, -1.5f, 1.5f);
		GUI::DragFloat("DeltaV", &m_Desc.fDeltaV, 0.01f, -1.5f, 1.5f);
		GUI::DragFloat3("DeltaScale", (_float*)&m_Desc.vDeltaScale, 0.05f, -10.f, 10.f);
		GUI::DragFloat3("DeltaTranslation", (_float*)&m_Desc.vDeltaTranslation, 0.05f, -10.f, 10.f);
		GUI::DragFloat3("DeltaRotation", (_float*)&m_Desc.vDeltaRotation, 0.05f, -10.f, 10.f);

	}
	GUI::PopItemWidth();
}
