#include "pch.h"
#include "EffectObject.h"
#include "GameInstance.h"

CEffectObject::CEffectObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CGameObject(pDevice, pContext)
{

}
CEffectObject::CEffectObject(const CEffectObject& rhs)
	:CGameObject(rhs)
{

}

void CEffectObject::Priority_Update(_float fTimeDelta)
{

}
void CEffectObject::Update(_float fTimeDelta)
{
	m_Desc.fAccumulatedTime += fTimeDelta;
	if (m_Desc.fAccumulatedTime >= m_Desc.fMaximumTime) {
		if (false == m_Desc.bRepeat) {
			return;
		}
		else {
			RepeatEffect();
		}
	}
	ApplyDelta(fTimeDelta);

}
void CEffectObject::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::BLEND, this, *vPos, m_pTransformCom->Get_Radius());
}
HRESULT CEffectObject::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	if (FAILED(m_pDiffuseTextureCom->Bind_ShaderResource(m_pShaderCom, "g_DiffuseTexture", m_Desc.iDiffuseTextureIndex))) {
		return E_FAIL;
	}
	if (FAILED(m_pMaskingTextureCom->Bind_ShaderResource(m_pShaderCom, "g_MaskingTexture", m_Desc.iMaskingTextureIndex))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Begin(m_Desc.iCurrentShaderPass))) {
		return E_FAIL;
	}
	if (FAILED(m_pMeshes[m_Desc.iCurrentMeshIndex]->Bind_Resources())) {
		return E_FAIL;
	}
	if (FAILED(m_pMeshes[m_Desc.iCurrentMeshIndex]->Render())) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CEffectObject::SaveAsBinary(HANDLE hFile, DWORD& dwByte)
{
	DWORD dwEstimatedByte = Get_ByteSize();
	WriteFile(hFile, &dwEstimatedByte, sizeof(DWORD), &dwByte, nullptr);

	_uint iSize = (_uint)m_Info.size() * (_uint)sizeof(BLOCKINFO);
	WriteFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr);
	WriteFile(hFile, m_Info.data(), iSize, &dwByte, nullptr);
	WriteFile(hFile, m_pTransformCom->Get_WorldMatrixPtr(), sizeof(_float4x4), &dwByte, nullptr);
	return S_OK;
}

DWORD CEffectObject::Get_ByteSize()
{
	return (DWORD)((DWORD)sizeof(_uint) + (DWORD)(((_uint)m_Info.size()) * (_uint)(sizeof(BLOCKINFO))) + (DWORD)sizeof(_float4x4));
}
HRESULT CEffectObject::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	DWORD dwEstimatedByte = {};
	if (!ReadFile(hFile, &dwEstimatedByte, sizeof(DWORD), &dwByte, nullptr)) {
		return E_FAIL;
	}
	_uint iSize = {};
	if (!ReadFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr)) {
		return E_FAIL;
	}
	m_Info.resize(iSize / sizeof(BLOCKINFO));
	if (!ReadFile(hFile, m_Info.data(), iSize, &dwByte, nullptr)) {
		return E_FAIL;
	}
	_float4x4 tempWorldMatrix = {};
	if (!ReadFile(hFile, &tempWorldMatrix, sizeof(_float4x4), &dwByte, nullptr)) {
		return E_FAIL;
	}
	m_pTransformCom->Set_WorldMatrix(tempWorldMatrix);
	Ready_BlockMap();
	return S_OK;
}
_int* CEffectObject::Get_MeshIndex()
{
	return &m_Desc.iCurrentMeshIndex;
}

_int* CEffectObject::Get_ShaderPassIndex()
{
	return &m_Desc.iCurrentShaderPass;
}

_int* CEffectObject::Get_DiffuseTextureIndex()
{
	return &m_Desc.iDiffuseTextureIndex;
}

_int* CEffectObject::Get_MaskingTextureIndex()
{
	return &m_Desc.iMaskingTextureIndex;
}

HRESULT CEffectObject::Initialize_Prototype()
{
	return S_OK;
}
HRESULT CEffectObject::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}
HRESULT CEffectObject::Bind_ShaderResources()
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
	return S_OK;
}
HRESULT CEffectObject::Ready_Components(void* pArg)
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
			m_pGameInstance->Find_Effects(FX_MESH)))) {
			return E_FAIL;
		}
	}
	{
		if (FAILED(Add_Component<CTexture>("Diffuse", g_iStaticLevel,
			&m_pDiffuseTextureCom,
			m_pGameInstance->Find_Textures(TEXT("Diffuse"))))) {
			return E_FAIL;
		}
	}
	{
		if (FAILED(Add_Component<CTexture>("Masking",g_iStaticLevel,
			&m_pMaskingTextureCom,
			m_pGameInstance->Find_Textures(TEXT("Masking"))))) {
			return E_FAIL;
		}
	}
	EFFECT_DESC* pDesc = static_cast<EFFECT_DESC*>(pArg);
	m_pMeshes = *pDesc->pMeshes;
	return S_OK;
}

void CEffectObject::RepeatEffect()
{
	m_pTransformCom->Set_WorldMatrix(m_Desc.matInitialTransform);
	m_Desc.fAccumulatedTime = 0.f;
}

void CEffectObject::ApplyDelta(_float fDeltaTime)
{
	_matrix matCurrent = m_pTransformCom->Get_XMWorldMatrix();
	_vector vScale{}, vRotq{}, vTrans{};
	XMMatrixDecompose(&vScale, &vRotq, &vTrans, matCurrent);

	vScale += XMLoadFloat3(&m_Desc.vDeltaScale) * fDeltaTime;
	{
		_vector vDeltaRot = XMLoadFloat3(&m_Desc.vDeltaRotation);
		_vector vDeltaQuat = XMQuaternionRotationRollPitchYaw(
			XMVectorGetX(vDeltaRot) * fDeltaTime,
			XMVectorGetY(vDeltaRot) * fDeltaTime,
			XMVectorGetZ(vDeltaRot) * fDeltaTime
		);
		vRotq = XMQuaternionMultiply(vRotq, vDeltaQuat);
	}
	vRotq = XMQuaternionNormalize(vRotq);
	vTrans += XMLoadFloat3(&m_Desc.vDeltaTranslation) * fDeltaTime;

	matCurrent = XMMatrixScalingFromVector(vScale)* XMMatrixRotationQuaternion(vRotq), XMMatrixTranslationFromVector(vTrans);
	m_pTransformCom->Set_WorldMatrix(matCurrent);
}

CEffectObject* CEffectObject::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectObject* pInstance = new CEffectObject(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectObject");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CEffectObject* CEffectObject::Clone(void* pArg, CGameObject* pOwner)
{
	CEffectObject* pInstance = new CEffectObject(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectObject");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CEffectObject::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pMaskingTextureCom);
	SAFE_RELEASE(m_pDiffuseTextureCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CEffectObject::Describe_Entity()
{
	GUI::PushItemWidth(150.f);
	{
		GUI::DragInt("DiffuseTextureIndex", &m_Desc.iDiffuseTextureIndex, 1.f, 0, m_pDiffuseTextureCom->Get_Size() - 1);
		GUI::DragInt("MaskingTextureIndex", &m_Desc.iMaskingTextureIndex, 1.f, 0, m_pMaskingTextureCom->Get_Size() - 1);
		GUI::Text("bRepeat = %d", m_Desc.bRepeat); GUI::SameLine();
		if (GUI::Button("Toggle Repeatable")) {
			m_Desc.bRepeat = NOT(m_Desc.bRepeat);
		}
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
		GUI::DragFloat("DeltaU", &m_Desc.fDeltaU, 0.01f, -1.f, 1.f);
		GUI::DragFloat("DeltaV", &m_Desc.fDeltaV, 0.01f, -1.f, 1.f);
		GUI::DragFloat3("DeltaScale", (_float*)&m_Desc.vDeltaScale, 0.05f, -1.f, 1.f);
		GUI::DragFloat3("DeltaTranslation", (_float*)&m_Desc.vDeltaTranslation, 0.05f, -1.f, 1.f);
		GUI::DragFloat3("DeltaRotation", (_float*)&m_Desc.vDeltaRotation, 0.05f, -1.f, 1.f);

	}
	GUI::PopItemWidth();
}

/*
	GUI::DragInt("ShaderPassIndex", &m_iCurrentShaderPass, 1.f, 0, ENUM_CLASS(SHADER_PASS_MESH::END));
	GUI::DragInt("DiffuseTextureIndex", &m_DiffuseTextureIndex, 1.f, 0, m_pDiffuseTextureCom->Get_Size() -1);
	GUI::DragInt("MaskingTextureIndex", &m_MaskingTextureIndex, 1.f, 0, m_pMaskingTextureCom->Get_Size() -1);
	

*/