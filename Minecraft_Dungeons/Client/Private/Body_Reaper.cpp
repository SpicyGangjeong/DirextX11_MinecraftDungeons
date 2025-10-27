#include "pch.h"
#include "Body_Reaper.h"
#include "GameInstance.h"
#include "InfoInstance.h"
#include "PlayerInfo.h"
#include "Player.h"

CBody_Reaper::CBody_Reaper(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPartObject(pDevice, pContext)
{
}

CBody_Reaper::CBody_Reaper(const CBody_Reaper& rhs)
	: CPartObject(rhs)
{
}

HRESULT CBody_Reaper::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CBody_Reaper::Initialize(void* pArg)
{
	Body_Reaper_DESC* pDesc = static_cast<Body_Reaper_DESC*> (pArg);
	m_pParentState = pDesc->pParentState;
	m_pStance = pDesc->pStance;

	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	XMStoreFloat3(&m_vRimLightColor, CMyTools::ColorRGBA_HEXtoVECTOR((_uint)0x45050aff));

	return S_OK;
}

void CBody_Reaper::Priority_Update(_float fTimeDelta)
{

}

void CBody_Reaper::Update(_float fTimeDelta)
{
	//GUI::Begin("RimLight");
	//GUI::DragFloat("Rim Power", &m_fRimLightPower, 0.1f, 0.f, 100.f);
	//GUI::DragFloat("Rim Strength", &m_fRimLightStrength, 0.01f, 0.f, 5.f);
	//GUI::ColorEdit3("Rim Color", &m_vRimLightColor.x);
	//GUI::End();
	m_pModelCom->Play_Animation(fTimeDelta * CInfoInstance::GetInstance()->Get_Stat(ENUM_CLASS(CPlayerInfo::STAT::SPEED)));

	XMStoreFloat4x4(&m_CombinedWorldMatrix,
		XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr()));
}

void CBody_Reaper::Late_Update(_float fTimeDelta)
{
	if (*m_pStance == STANCE::REAPER) {
		_float4* vPos = (_float4*)(m_CombinedWorldMatrix.m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::SHADOW, this, *vPos, m_pTransformCom->Get_Radius());
		m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
	}
}

HRESULT CBody_Reaper::Render()
{
	if (FAILED(Bind_ShaderResources())){
		return E_FAIL;
	}

	_uint		iNumMeshes = m_pModelCom->Get_NumMeshes();

	//m_pShaderCom->Bind_SRV("g_NormalTexture", nullptr);
	for (_uint i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_BoneMatrices(i, m_pShaderCom, "g_BoneMatrices"))) {
			return E_FAIL;
		}

		if (FAILED(m_pModelCom->Bind_Material(i, m_pShaderCom, "g_DiffuseTexture", aiTextureType_DIFFUSE, 0))){
			return E_FAIL;
		}
		if (FAILED(m_pModelCom->Bind_Material(i, m_pShaderCom, "g_NormalTexture", aiTextureType_NORMALS, 0))) {
			return E_FAIL;
		}

		if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_ANIM::DEFAULT)))){
			return E_FAIL;
		}

		if (FAILED(m_pModelCom->Render(i))){
			return E_FAIL;
		}
	}


	return S_OK;
}

HRESULT CBody_Reaper::Render_Shadow()
{
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matWorld", &m_CombinedWorldMatrix))) {
		return E_FAIL;
	}

	if (FAILED(m_pGameInstance->Bind_Shadow_Resource(m_pShaderCom, "g_matView", D3DTS::VIEW))) {
		return E_FAIL;
	}

	if (FAILED(m_pGameInstance->Bind_Shadow_Resource(m_pShaderCom, "g_matProj", D3DTS::PROJ))) {
		return E_FAIL;
	}

	_uint		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (_uint i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_BoneMatrices(i, m_pShaderCom, "g_BoneMatrices"))) {
			return E_FAIL;
		}

		if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_ANIM::SHADOW)))) {
			return E_FAIL;
		}

		if (FAILED(m_pModelCom->Render(i))) {
			return E_FAIL;
		}
	}
	return S_OK;
}

HRESULT CBody_Reaper::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC DescTransfrom = {};
	DescTransfrom.fRadius = 30.f;
	DescTransfrom.fRotationPerSec = 0.f;
	DescTransfrom.fSpeedPerSec = 0.f;
	if (FAILED(__super::Ready_Components(&DescTransfrom))) {
		return E_FAIL;
	}
	/* Com_Model */
	if (FAILED(Add_Component<CModel>("Main_CModel", g_iStaticLevel,
		static_cast<CModel**>(&m_pModelCom), m_pGameInstance->Find_Model_Desc(TEXT("Desc_Reaper"))))) {
		return E_FAIL;
	}
	m_pModelCom->ReallocateResources(m_pParentTransformCom);
	
	/* Com_Shader */
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		static_cast<CShader**>(&m_pShaderCom), m_pGameInstance->Find_Shader_Effects(FX_ANIMMESH)))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CBody_Reaper::Bind_ShaderResources()
{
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
	if (FAILED(m_pShaderCom->Bind_RawValue("g_vCamPosition", m_pGameInstance->Get_CamPosition(), sizeof(_float4)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_bRimLight", &m_bRimLight, sizeof(_bool)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fRimStrength", &m_fRimLightStrength, sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fRimPower", &m_fRimLightPower, sizeof(_float)))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_RawValue("g_vRimColor", &m_vRimLightColor, sizeof(_float3)))) {
		return E_FAIL;
	}
	return S_OK;
}

CBody_Reaper* CBody_Reaper::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CBody_Reaper* pInstance = new CBody_Reaper(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CBody_Reaper");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CBody_Reaper* CBody_Reaper::Clone(void* pArg, class CGameObject* pOWner)
{
	CBody_Reaper* pInstance = new CBody_Reaper(*this);
	pInstance->m_pOwner = pOWner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CBody_Reaper");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CBody_Reaper::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CBody_Reaper::Describe_Entity()
{
}
