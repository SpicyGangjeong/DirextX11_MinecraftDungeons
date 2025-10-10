#include "pch.h"
#include "EffectObject.h"
#include "GameInstance.h"

CEffectObject::CEffectObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CPartObject(pDevice, pContext)
{
}

CEffectObject::CEffectObject(const CEffectObject& rhs)
	:CPartObject(rhs)
{
}

HRESULT CEffectObject::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_SRV("g_DiffuseTexture", m_Desc.Resources.pDiffuseSRV))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_SRV("g_MaskingTexture", m_Desc.Resources.pMaskingSRV))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Begin(m_Desc.Info.iCurrentShaderPass))) {
		return E_FAIL;
	}
	if (FAILED(m_Desc.Resources.pMesh->Bind_Resources())) {
		return E_FAIL;
	}
	if (FAILED(m_Desc.Resources.pMesh->Render())) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CEffectObject::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CEffectObject::Ready_Components(void* pArg)
{
	{
		CTransform::TRANSFORM_DESC Desc = {};
		Desc.fRadius = 10.f;
		Desc.fRotationPerSec = XMConvertToRadians(60.f);
		Desc.fSpeedPerSec = 20.f;
		if (FAILED(__super::Ready_Components(&Desc))) {
			return E_FAIL;
		}
	}
	{
		/* Com_Shader */
		if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel, &m_pShaderCom,
			m_pGameInstance->Find_Shader_Effects(TEXT("FX_MESH"))))) {
			return E_FAIL;
		}
	}
	{
		EFFECT_INITIALIZE_DESC* pInitialDesc = static_cast<EFFECT_INITIALIZE_DESC*>(pArg);
		m_Desc.Info = pInitialDesc->pDesc->Info;
		m_Desc.Resources = pInitialDesc->pDesc->Resources;
		SAFE_ADDREF(m_Desc.Resources.pMesh);
		SAFE_ADDREF(m_Desc.Resources.pDiffuseSRV);
		SAFE_ADDREF(m_Desc.Resources.pMaskingSRV);

		m_vScale = pInitialDesc->vScale;
		m_vRadian = pInitialDesc->vRadian;
		m_vTranslation = pInitialDesc->vTranslation;
		InitializeEffect();
	}
	return S_OK;
}

void CEffectObject::InitializeEffect()
{
	m_pTransformCom->Set_WorldMatrix(XMLoadFloat4x4(&m_Desc.Info.matInitialTransform));
	{
		_vector vScale{}, vRotq{}, vTrans{};
		XMMatrixDecompose(&vScale, &vRotq, &vTrans, XMLoadFloat4x4(&m_Desc.Info.matInitialTransform));

		vScale *= XMLoadFloat3(&m_vScale);
		{
			_vector vDeltaRot = XMLoadFloat3(&m_vRadian);
			_vector vDeltaQuat = XMQuaternionRotationRollPitchYaw(
				XMVectorGetX(vDeltaRot),
				XMVectorGetY(vDeltaRot),
				XMVectorGetZ(vDeltaRot)
			);
			vRotq = XMQuaternionMultiply(vRotq, vDeltaQuat);
		}
		vRotq = XMQuaternionNormalize(vRotq);
		vTrans += XMLoadFloat3(&m_vTranslation);

		m_pTransformCom->Set_WorldMatrix(XMMatrixScalingFromVector(vScale) * XMMatrixRotationQuaternion(vRotq) * XMMatrixTranslationFromVector(vTrans));
	}
	m_Desc.Info.fAccumulatedTime = 0.f;
}

void CEffectObject::ApplyDelta(_float fDeltaTime)
{
	_matrix matCurrent = m_pTransformCom->Get_XMWorldMatrix();
	_vector vRight = m_pTransformCom->Get_State(STATE::RIGHT);
	_vector vUp = m_pTransformCom->Get_State(STATE::UP);
	_vector vLook = m_pTransformCom->Get_State(STATE::LOOK);
	_vector vScale{}, vRotq{}, vTrans{};
	XMMatrixDecompose(&vScale, &vRotq, &vTrans, matCurrent);

	vScale += XMLoadFloat3(&m_Desc.Info.vDeltaScale) * fDeltaTime;
	{
		_vector vDeltaRot = XMLoadFloat3(&m_Desc.Info.vDeltaRotation);
		_vector vDeltaQuat = XMQuaternionRotationRollPitchYaw(
			XMVectorGetX(vDeltaRot) * fDeltaTime,
			XMVectorGetY(vDeltaRot) * fDeltaTime,
			XMVectorGetZ(vDeltaRot) * fDeltaTime
		);
		vRotq = XMQuaternionMultiply(vRotq, vDeltaQuat);
	}
	vRotq = XMQuaternionNormalize(vRotq);
	vTrans += (m_Desc.Info.vDeltaTranslation.x * vRight  + m_Desc.Info.vDeltaTranslation.y * vUp + m_Desc.Info.vDeltaTranslation.z * vLook) * fDeltaTime;

	matCurrent = XMMatrixScalingFromVector(vScale) * XMMatrixRotationQuaternion(vRotq) * XMMatrixTranslationFromVector(vTrans);
	m_pTransformCom->Set_WorldMatrix(matCurrent);
}
void CEffectObject::Free()
{
	__super::Free();

	SAFE_RELEASE(m_Desc.Resources.pMesh);
	SAFE_RELEASE(m_Desc.Resources.pDiffuseSRV);
	SAFE_RELEASE(m_Desc.Resources.pMaskingSRV);
	SAFE_RELEASE(m_pShaderCom);
}
