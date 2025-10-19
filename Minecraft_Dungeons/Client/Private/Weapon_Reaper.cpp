#include "pch.h"
#include "Weapon_Reaper.h"
#include "GameInstance.h"
#include "Player.h"

CWeapon_Reaper::CWeapon_Reaper(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPartObject(pDevice, pContext)
{
}

CWeapon_Reaper::CWeapon_Reaper(const CWeapon_Reaper& rhs)
	: CPartObject(rhs)
{
}

HRESULT CWeapon_Reaper::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CWeapon_Reaper::Initialize(void* pArg)
{
	Weapon_Reaper_DESC* pDesc = static_cast<Weapon_Reaper_DESC*> (pArg);
	m_pStance = pDesc->pStance;
	m_pSocketMatrix = pDesc->pSocketMatrix;
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	m_pTransformCom->Rotation(0.f, 0.f, XMConvertToRadians(90));
	return S_OK;
}

void CWeapon_Reaper::Priority_Update(_float fTimeDelta)
{
}

void CWeapon_Reaper::Update(_float fTimeDelta)
{
	_matrix socketMatrix = XMLoadFloat4x4(m_pSocketMatrix);

	for (int i = 0; i < 3; ++i) {
		socketMatrix.r[i] = XMVector3Normalize(socketMatrix.r[i]);
	}

	XMStoreFloat4x4(&m_CombinedWorldMatrix,
		XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * socketMatrix * XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr()));

	m_pTrailCom->Update_Trail(XMLoadFloat4x4(&m_CombinedWorldMatrix));
}

void CWeapon_Reaper::Late_Update(_float fTimeDelta)
{
	if (*m_pStance == STANCE::REAPER) {
		_float4* vPos = (_float4*)(m_CombinedWorldMatrix.m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::SHADOW, this, *vPos, m_pTransformCom->Get_Radius());
		m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
	}
}

HRESULT CWeapon_Reaper::Render()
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


		if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_MESH::DEFAULT)))) {
			return E_FAIL;
		}

		if (FAILED(m_pModelCom->Render(i))) {
			return E_FAIL;
		}
	}
	_float4x4 matIden = {};
	XMStoreFloat4x4(&matIden, XMMatrixIdentity());
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matWorld", &matIden))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_MESH::DEFAULT)))) {
		return E_FAIL;
	}
	if (FAILED(m_pTrailCom->Bind_Resources())) {
		return E_FAIL;
	}
	if (FAILED(m_pTrailCom->Render())) {
		return E_FAIL;
	}


	return S_OK;
}

HRESULT CWeapon_Reaper::Render_Shadow()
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
		if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_MESH::SHADOW)))){
			return E_FAIL;
		}

		if (FAILED(m_pModelCom->Render(i))){
			return E_FAIL;
		}
	}
	return S_OK;
}


HRESULT CWeapon_Reaper::Ready_Components(void* pArg)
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
		static_cast<CModel**>(&m_pModelCom), m_pGameInstance->Find_Model_Desc(TEXT("Desc_Reaper_Dagger"))))) {
		return E_FAIL;
	}
	m_pModelCom->ReallocateResources(m_pParentTransformCom);

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		static_cast<CShader**>(&m_pShaderCom), m_pGameInstance->Find_Shader_Effects(FX_MESH)))) {
		return E_FAIL;
	}

	if (FAILED(Add_Component<CVIBuffer_Trail>("Main_CVIBuffer_Trail", g_iStaticLevel, &m_pTrailCom))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CWeapon_Reaper::Bind_ShaderResources()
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
	return S_OK;
}

CWeapon_Reaper* CWeapon_Reaper::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CWeapon_Reaper* pInstance = new CWeapon_Reaper(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CWeapon_Reaper");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CWeapon_Reaper* CWeapon_Reaper::Clone(void* pArg, class CGameObject* pOWner)
{
	CWeapon_Reaper* pInstance = new CWeapon_Reaper(*this);
	pInstance->m_pOwner = pOWner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CWeapon_Reaper");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CWeapon_Reaper::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTrailCom);
	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CWeapon_Reaper::Describe_Entity()
{
}
