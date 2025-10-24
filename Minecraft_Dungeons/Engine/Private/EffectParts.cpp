#include "pch.h"
#include "EffectParts.h"
#include "EffectGroup.h"
#include "GameInstance.h"

CEffectParts::CEffectParts(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CPartObject(pDevice, pContext)
{
}

CEffectParts::CEffectParts(const CEffectParts& rhs)
	:CPartObject(rhs)
{
}

void CEffectParts::Priority_Update(_float fTimeDelta)
{
}
void CEffectParts::Update(_float fTimeDelta)
{
	GUI::Text("%f", m_fDisolveRatio);
	m_fDisolveRatio = m_Desc.Info.fAccumulatedTime / m_Desc.Info.fMaximumTime;
	if (true == m_bVisible) {
		{
			m_Desc.Info.fAccumulatedTime += fTimeDelta;
			if (m_Desc.Info.fAccumulatedTime >= m_Desc.Info.fMaximumTime) {
				if (false == m_Desc.Info.bRepeat) {
					m_Desc.Info.fAccumulatedTime = m_Desc.Info.fMaximumTime;
					m_bVisible = false;
					if (nullptr != m_funcOnEnd) {
						m_funcOnEnd(this);
					}
					return;
				}
				else {
					InitializeEffect();
				}
			}
			ApplyDelta(fTimeDelta);
		}
		XMStoreFloat4x4(&m_CombinedWorldMatrix,
			XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr()));
	}
}
void CEffectParts::Late_Update(_float fTimeDelta)
{
	if (true == isDead()) {
		return;
	}
	if (true == m_bVisible) {
		_float4* vPos = (_float4*)(m_CombinedWorldMatrix.m[3]);
		Compute_Depth();
		m_pGameInstance->Add_RenderGroup(RENDER::BLUR, this, *vPos, m_pTransformCom->Get_Radius());
		m_pGameInstance->Add_RenderGroup(RENDER::BLEND, this, *vPos, m_pTransformCom->Get_Radius());
	}
}
HRESULT CEffectParts::Render()
{
	if (true == isDead()) {
		return S_OK;
	}
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	if (FAILED(m_pEffectGroup->Binding_DisolvingResource(m_pShaderCom))) {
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
HRESULT CEffectParts::Render_Blur()
{
	return Render();
}
void CEffectParts::InitializeEffectPart()
{
	InitializeEffect();
	m_bVisible = true;
}
void CEffectParts::Set_Visible(_bool bVisible)
{
	m_bVisible = bVisible;
}
void CEffectParts::Set_AccumulatedTime(_float fTime)
{
	m_Desc.Info.fAccumulatedTime = fTime;
}
void CEffectParts::Set_MaximumLifeTime(_float fTime)
{
	m_Desc.Info.fMaximumTime = fTime;
}
_float CEffectParts::Get_ProgressRatio() const
{
	return m_Desc.Info.fAccumulatedTime / m_Desc.Info.fMaximumTime;
}
HRESULT CEffectParts::Initialize_Prototype()
{
	return S_OK;
}
HRESULT CEffectParts::Initialize(void* pArg)
{
	m_pEffectGroup = static_cast<CEffectGroup*>(m_pOwner);
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CEffectParts::Ready_Components(void* pArg)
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
		EFFECT_PARTS_DESC* pInitialDesc = static_cast<EFFECT_PARTS_DESC*>(pArg);
		m_Desc.Info = pInitialDesc->LoadedDesc.Info;
		m_Desc.Resources = pInitialDesc->LoadedDesc.Resources;
		m_funcAdditionalBidingResources_AlphaBlend = pInitialDesc->funcAdditionalBidingResources_AlphaBlend;
		m_funcOnEnd = pInitialDesc->funcOnEnd;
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
HRESULT CEffectParts::Bind_ShaderResources()
{
	if (m_bDead == true) {
		return S_OK;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matWorld", &m_CombinedWorldMatrix))) {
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
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fTime", &m_Desc.Info.fAccumulatedTime, sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fDisolveRatio", &m_fDisolveRatio, sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fDeltaU", &m_Desc.Info.fDeltaU, sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fDeltaV", &m_Desc.Info.fDeltaV, sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_bUVTargetDiffuse", &m_Desc.Info.bUVTargetDiffuse, sizeof(_bool)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_bAdditiveDisolve", &m_Desc.Info.bAdditiveDisolve, sizeof(_bool)))) {
		return E_FAIL;
	}
	if (nullptr != m_funcAdditionalBidingResources_AlphaBlend) {
		m_funcAdditionalBidingResources_AlphaBlend(this);
	}
	return S_OK;
}
void CEffectParts::InitializeEffect()
{
	m_pTransformCom->Set_WorldMatrix(XMLoadFloat4x4(&m_Desc.Info.matInitialTransform));
	{
		_vector vScale{}, vRotq{}, vTrans{};
		XMMatrixDecompose(&vScale, &vRotq, &vTrans, XMLoadFloat4x4(&m_Desc.Info.matInitialTransform));

		vScale *= XMLoadFloat3(&m_vScale);
		_vector vRot = XMQuaternionRotationRollPitchYawFromVector(XMLoadFloat3(&m_vRadian));
		vRotq = XMQuaternionNormalize(XMQuaternionMultiply(vRotq, vRot));
		vTrans += XMLoadFloat3(&m_vTranslation);

		m_pTransformCom->Set_WorldMatrix(XMMatrixScalingFromVector(vScale) * XMMatrixRotationQuaternion(vRotq) * XMMatrixTranslationFromVector(vTrans));
	}
	m_Desc.Info.fAccumulatedTime = 0.f;
}

void CEffectParts::ApplyDelta(_float fDeltaTime)
{
	_matrix matCurrent = m_pTransformCom->Get_XMWorldMatrix();
	_vector vRight = m_pTransformCom->Get_State(STATE::RIGHT);
	_vector vUp = m_pTransformCom->Get_State(STATE::UP);
	_vector vLook = m_pTransformCom->Get_State(STATE::LOOK);
	_vector vScale{}, vRotq{}, vTrans{};
	XMMatrixDecompose(&vScale, &vRotq, &vTrans, matCurrent);

	vScale += XMLoadFloat3(&m_Desc.Info.vDeltaScale) * fDeltaTime;
	vRotq = XMQuaternionNormalize(XMQuaternionMultiply(vRotq, XMQuaternionRotationRollPitchYawFromVector(fDeltaTime * XMLoadFloat3(&m_Desc.Info.vDeltaRotation))));
	vTrans += (m_Desc.Info.vDeltaTranslation.x * vRight  + m_Desc.Info.vDeltaTranslation.y * vUp + m_Desc.Info.vDeltaTranslation.z * vLook) * fDeltaTime;

	matCurrent = XMMatrixScalingFromVector(vScale) * XMMatrixRotationQuaternion(vRotq) * XMMatrixTranslationFromVector(vTrans);
	m_pTransformCom->Set_WorldMatrix(matCurrent);
}
CEffectParts* CEffectParts::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CEffectParts* pInstance = new CEffectParts(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CEffectParts");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CEffectParts* CEffectParts::Clone(void* pArg, class CGameObject* pOwner)
{
	CEffectParts* pInstance = new CEffectParts(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CEffectParts");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CEffectParts::Free()
{
	__super::Free();

	SAFE_RELEASE(m_Desc.Resources.pMesh);
	SAFE_RELEASE(m_Desc.Resources.pDiffuseSRV);
	SAFE_RELEASE(m_Desc.Resources.pMaskingSRV);
	SAFE_RELEASE(m_pShaderCom);
}
void CEffectParts::Describe_Entity()
{
}