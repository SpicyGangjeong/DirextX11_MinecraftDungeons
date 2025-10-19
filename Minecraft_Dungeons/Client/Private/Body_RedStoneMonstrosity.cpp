#include "pch.h"
#include "Body_RedStoneMonstrosity.h"
#include "GameInstance.h"
#include "Player.h"

CBody_RedStoneMonstrosity::CBody_RedStoneMonstrosity(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPartObject(pDevice, pContext)
{
}

CBody_RedStoneMonstrosity::CBody_RedStoneMonstrosity(const CBody_RedStoneMonstrosity& rhs)
	: CPartObject(rhs)
{
}

HRESULT CBody_RedStoneMonstrosity::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CBody_RedStoneMonstrosity::Initialize(void* pArg)
{
	Body_RedStoneMonstrosity_DESC* pDesc = static_cast<Body_RedStoneMonstrosity_DESC*> (pArg);
	m_pParentState = pDesc->pParentState;

	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

void CBody_RedStoneMonstrosity::Priority_Update(_float fTimeDelta)
{

}

void CBody_RedStoneMonstrosity::Update(_float fTimeDelta)
{
	m_pModelCom->Play_Animation(fTimeDelta);

	XMStoreFloat4x4(&m_CombinedWorldMatrix,
		XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr()));
}

void CBody_RedStoneMonstrosity::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_CombinedWorldMatrix.m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CBody_RedStoneMonstrosity::Render()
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

		if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_ANIM::DEFAULT)))) {
			return E_FAIL;
		}

		if (FAILED(m_pModelCom->Render(i))) {
			return E_FAIL;
		}
	}


	return S_OK;
}

HRESULT CBody_RedStoneMonstrosity::Ready_Components(void* pArg)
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
		static_cast<CModel**>(&m_pModelCom), m_pGameInstance->Find_Model_Desc(TEXT("Desc_RedStoneMonstosity"))))) {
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

HRESULT CBody_RedStoneMonstrosity::Bind_ShaderResources()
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

CBody_RedStoneMonstrosity* CBody_RedStoneMonstrosity::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CBody_RedStoneMonstrosity* pInstance = new CBody_RedStoneMonstrosity(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CBody_RedStoneMonstrosity");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CBody_RedStoneMonstrosity* CBody_RedStoneMonstrosity::Clone(void* pArg, class CGameObject* pOWner)
{
	CBody_RedStoneMonstrosity* pInstance = new CBody_RedStoneMonstrosity(*this);
	pInstance->m_pOwner = pOWner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CBody_RedStoneMonstrosity");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CBody_RedStoneMonstrosity::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CBody_RedStoneMonstrosity::Describe_Entity()
{
}
