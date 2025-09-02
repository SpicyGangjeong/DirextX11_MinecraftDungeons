#include "pch.h"
#include "DummyObject.h"
#include "GameInstance.h"

CDummyObject::CDummyObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CDummyObject::CDummyObject(const CDummyObject& rhs)
	: CGameObject(rhs)
{
}

HRESULT CDummyObject::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CDummyObject::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))){
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))){
		return E_FAIL;
	}


	return S_OK;
}

void CDummyObject::Priority_Update(_float fTimeDelta)
{
}

void CDummyObject::Update(_float fTimeDelta)
{
	if (m_pGameInstance->Key_Down(DIK_0)) {
		m_pModelCom->Change_AnimationIndex(0, true);
	}
	else if (m_pGameInstance->Key_Down(DIK_1)) {
		m_pModelCom->Change_AnimationIndex(1, true);
	}
	else if (m_pGameInstance->Key_Down(DIK_2)) {
		m_pModelCom->Change_AnimationIndex(2, true);
	}
	else if (m_pGameInstance->Key_Down(DIK_3)) {
		m_pModelCom->Change_AnimationIndex(3, true);
	}
	else if (m_pGameInstance->Key_Down(DIK_4)) {
		m_pModelCom->Change_AnimationIndex(4, true);
	}
	m_pModelCom->Play_Animation(fTimeDelta);
}

void CDummyObject::Late_Update(_float fTimeDelta)
{

	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this);
}

HRESULT CDummyObject::Render()
{
	ID3D11RasterizerState* pRsOld = {};
	m_pContext->RSGetState(&pRsOld);
	m_pGameInstance->Set_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_NOCULL"));

	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}


	_uint		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (_uint i = 0; i < iNumMeshes; i++)
	{
		if (m_pModelCom->Get_Type() == MODEL::ANIM) {
			if (FAILED(m_pModelCom->Bind_BoneMatrices(i, m_pShaderCom, "g_BoneMatrices"))) {
				return E_FAIL;
			}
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




	m_pContext->RSSetState(pRsOld);
	SAFE_RELEASE(pRsOld);

	return S_OK;
}

HRESULT CDummyObject::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}


	return S_OK;
}

HRESULT CDummyObject::Bind_ShaderResources()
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
	return S_OK;
}

CDummyObject* CDummyObject::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CDummyObject* pInstance = new CDummyObject(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CDummyObject");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CDummyObject::Clone(void* pArg, class CGameObject* pOwner)
{
	CDummyObject* pInstance = new CDummyObject(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CDummyObject");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CDummyObject::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CDummyObject::Describe_Entity()
{
}
