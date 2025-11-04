#include "pch.h"
#include "Body_Valtan.h"
#include "MyTools.h"
#include "GameInstance.h"
#include "EffectGroup_Valtan_BackBoneGas.h"
#include "Player.h"

CBody_Valtan::CBody_Valtan(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPartObject(pDevice, pContext)
{
}

CBody_Valtan::CBody_Valtan(const CBody_Valtan& rhs)
	: CPartObject(rhs)
{
}

HRESULT CBody_Valtan::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CBody_Valtan::Initialize(void* pArg)
{
	Body_Valtan_DESC* pDesc = static_cast<Body_Valtan_DESC*> (pArg);
	m_pParentState = pDesc->pParentState;

	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	CEffectGroup::EFFECTGROUP_DESC Desc{};
	Desc.fAnimDuration = Desc.fMaximumLifeTime = FLT_MAX;
	Desc.fPlaySpeed = 1.f;
	Desc.vEulerRadian = { };
	Desc.vScale = { 1.f, 1.f, 1.f };
	XMStoreFloat3(&Desc.vTranslation, m_pTransformCom->Get_State(STATE::POSITION));
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer< CEffectGroup_Valtan_BackBoneGas>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, this, (CGameObject**)&m_pEffectGroup))) {
		return E_FAIL;
	}

	SAFE_ADDREF(m_pEffectGroup);

	//XMStoreFloat3(&m_vRimLightColor, CMyTools::ColorRGBA_HEXtoVECTOR((_uint)0x254DDAFFFF));


	return S_OK;
}

void CBody_Valtan::Priority_Update(_float fTimeDelta)
{

}

void CBody_Valtan::Update(_float fTimeDelta)
{
	//GUI::Begin("RimLight");
	//GUI::DragFloat("Rim Power", &m_fRimLightPower, 0.1f, 0.f, 100.f);
	//GUI::DragFloat("Rim Strength", &m_fRimLightStrength, 0.01f, 0.f, 100.f);
	//GUI::ColorEdit3("Rim Color", &m_vRimLightColor.x);
	//GUI::End();
	m_pModelCom->Play_Animation(fTimeDelta);

	XMStoreFloat4x4(&m_CombinedWorldMatrix,
		XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr()));
	;
	m_pEffectGroup->Find_Component<CTransform>("Main_CTransform")->Set_State(STATE::POSITION, (XMLoadFloat4x4(m_pModelCom->Get_BoneMatrixPtr("b_tail_f_01")) * XMLoadFloat4x4(&m_CombinedWorldMatrix)).r[3]);
}

void CBody_Valtan::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_CombinedWorldMatrix.m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::SHADOW, this, *vPos, m_pTransformCom->Get_Radius());
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CBody_Valtan::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}

	_uint		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (_uint i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_BoneMatrices(i, m_pShaderCom, "g_BoneMatrices"))) {
			return E_FAIL;
		}

		if (FAILED(m_pModelCom->Bind_Material(i, m_pShaderCom, "g_DiffuseTexture", aiTextureType_DIFFUSE, 0))) {
			return E_FAIL;
		}
		if (FAILED(m_pModelCom->Bind_Material(i, m_pShaderCom, "g_NormalTexture", aiTextureType_NORMALS, 0))) {
			return E_FAIL;
		}

		if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_ANIM::DEFAULT)))) {
			return E_FAIL;
		}

		if (FAILED(m_pModelCom->Render(i))) {
			return E_FAIL;
		}
	}


	return S_OK;
}

HRESULT CBody_Valtan::Render_Shadow()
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

		if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_MESH::SHADOW)))) {
			return E_FAIL;
		}
		if (FAILED(m_pModelCom->Render(i))) {
			return E_FAIL;
		}
	}
	return S_OK;
}

HRESULT CBody_Valtan::Ready_Components(void* pArg)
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
		static_cast<CModel**>(&m_pModelCom), m_pGameInstance->Find_Model_Desc(TEXT("Desc_Valtan"))))) {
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

HRESULT CBody_Valtan::Bind_ShaderResources()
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

CBody_Valtan* CBody_Valtan::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CBody_Valtan* pInstance = new CBody_Valtan(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CBody_Valtan");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CBody_Valtan* CBody_Valtan::Clone(void* pArg, class CGameObject* pOWner)
{
	CBody_Valtan* pInstance = new CBody_Valtan(*this);
	pInstance->m_pOwner = pOWner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CBody_Valtan");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CBody_Valtan::Free()
{
	__super::Free();

	if (nullptr != m_pEffectGroup) {
		m_pEffectGroup->Set_Dead();
		SAFE_RELEASE(m_pEffectGroup);
	}
	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CBody_Valtan::Describe_Entity()
{
}
