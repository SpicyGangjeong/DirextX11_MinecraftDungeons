#include "pch.h"
#include "Weapon_Bow.h"
#include "GameInstance.h"
#include "Player.h"

CWeapon_Bow::CWeapon_Bow(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPartObject(pDevice, pContext)
{
}

CWeapon_Bow::CWeapon_Bow(const CWeapon_Bow& rhs)
	: CPartObject(rhs)
{
}

HRESULT CWeapon_Bow::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CWeapon_Bow::Initialize(void* pArg)
{
	Weapon_Bow_DESC* pDesc = static_cast<Weapon_Bow_DESC*> (pArg);
	m_pSocketMatrix = pDesc->pSocketMatrix;
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	_float vRot[3] = { 341.f, 75.f, 98.f };
	//GUI::DragFloat3("X Y Z", (vRot), 1.f, 0.f, 360.f);
	m_pTransformCom->Rotation(XMConvertToRadians(vRot[0]), XMConvertToRadians(vRot[1]), XMConvertToRadians(vRot[2]));
	return S_OK;
}

void CWeapon_Bow::Priority_Update(_float fTimeDelta)
{
}

void CWeapon_Bow::Update(_float fTimeDelta)
{
	_matrix socketMatrix = XMLoadFloat4x4(m_pSocketMatrix);

	for (int i = 0; i < 3; ++i) {
		socketMatrix.r[i] = XMVector3Normalize(socketMatrix.r[i]);
	}

	XMStoreFloat4x4(&m_CombinedWorldMatrix,
		XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * socketMatrix * XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr()));
}

void CWeapon_Bow::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_CombinedWorldMatrix.m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::SHADOW, this, *vPos, m_pTransformCom->Get_Radius());
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CWeapon_Bow::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}

	if (FAILED(m_pModelCom->Bind_BoneMatrices(m_iMeshIndex, m_pShaderCom, "g_BoneMatrices"))) {
		return E_FAIL;
	}

	if (FAILED(m_pModelCom->Bind_Material(m_iMeshIndex, m_pShaderCom, "g_DiffuseTexture", aiTextureType_DIFFUSE, 0))) {
		return E_FAIL;
	}
	if (FAILED(m_pModelCom->Bind_Material(m_iMeshIndex, m_pShaderCom, "g_NormalTexture", aiTextureType_NORMALS, 0))) {
		return E_FAIL;
	}

	if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_MESH::DEFAULT)))) {
		return E_FAIL;
	}

	if (FAILED(m_pModelCom->Render(m_iMeshIndex))) {
		return E_FAIL;
	}


	return S_OK;
}

HRESULT CWeapon_Bow::Render_Shadow()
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

_uint* CWeapon_Bow::Get_MeshIndexPtr()
{
	return &m_iMeshIndex;
}

HRESULT CWeapon_Bow::Ready_Components(void* pArg)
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
		static_cast<CModel**>(&m_pModelCom), m_pGameInstance->Find_Model_Desc(TEXT("Desc_Bow"))))) {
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

HRESULT CWeapon_Bow::Bind_ShaderResources()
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
	if (FAILED(m_pShaderCom->Bind_RawValue("g_bRimLight", &m_bRimLight, sizeof(_bool)))) {
		return E_FAIL;
	}
	return S_OK;
}

CWeapon_Bow* CWeapon_Bow::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CWeapon_Bow* pInstance = new CWeapon_Bow(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CWeapon_Bow");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CWeapon_Bow* CWeapon_Bow::Clone(void* pArg, class CGameObject* pOWner)
{
	CWeapon_Bow* pInstance = new CWeapon_Bow(*this);
	pInstance->m_pOwner = pOWner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CWeapon_Bow");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CWeapon_Bow::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CWeapon_Bow::Describe_Entity()
{
}
