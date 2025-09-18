#include "pch.h"
#include "Collider_Player.h"
#include "GameInstance.h"
#include "Player.h"

CCollider_Player::CCollider_Player(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPartObject(pDevice, pContext)
{
}

CCollider_Player::CCollider_Player(const CCollider_Player& rhs)
	: CPartObject(rhs)
{
}

HRESULT CCollider_Player::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CCollider_Player::Initialize(void* pArg)
{
	Collider_Player_DESC* pDesc = static_cast<Collider_Player_DESC*> (pArg);
	m_pParentState = pDesc->pParentState;

	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

void CCollider_Player::Priority_Update(_float fTimeDelta)
{
}

void CCollider_Player::Update(_float fTimeDelta)
{
	XMStoreFloat4x4(&m_CombinedWorldMatrix,
		XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr()));
}

void CCollider_Player::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_CombinedWorldMatrix.m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::BLEND, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CCollider_Player::Render()
{

	_float blendfactor[4] = { 0.f, 0.f, 0.f, 0.f };
	_uint r = 0xffffffff;
	ID3D11BlendState* pBSOld = { nullptr };
	m_pContext->OMGetBlendState(&pBSOld, blendfactor, &r);

	m_pGameInstance->Set_RenderState(RENDERSTATE::BLEND, TEXT("BS_BASIC"));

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

		if (FAILED(m_pShaderCom->Begin(0))) {
			return E_FAIL;
		}

		if (FAILED(m_pModelCom->Render(i))) {
			return E_FAIL;
		}
	}

	m_pContext->OMSetBlendState(pBSOld, blendfactor, r);
	SAFE_RELEASE(pBSOld);

	return S_OK;
}

HRESULT CCollider_Player::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC DescTransfrom = {};
	DescTransfrom.fRadius = 300.f;
	DescTransfrom.fRotationPerSec = 0.f;
	DescTransfrom.fSpeedPerSec = 0.f;
	if (FAILED(__super::Ready_Components(&DescTransfrom))) {
		return E_FAIL;
	}
	/* Com_Model */
	if (FAILED(Add_Component<CModel>(g_iStaticLevel,
		static_cast<CModel**>(&m_pModelCom), m_pGameInstance->Find_Model_Desc(TEXT("Desc_Box"))))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>(g_iStaticLevel,
		static_cast<CShader**>(&m_pShaderCom), m_pGameInstance->Find_Effects(FX_MESH)))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CCollider_Player::Bind_ShaderResources()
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
	return S_OK;
}

CCollider_Player* CCollider_Player::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CCollider_Player* pInstance = new CCollider_Player(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CCollider_Player");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CCollider_Player* CCollider_Player::Clone(void* pArg, class CGameObject* pOWner)
{
	CCollider_Player* pInstance = new CCollider_Player(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CCollider_Player");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CCollider_Player::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CCollider_Player::Describe_Entity()
{
}
