#include "pch.h"
#include "DummyObject.h"
#include "GameInstance.h"
#include "DummyCube.h"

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

	if (FAILED(Ready_Shadow())) {
		return E_FAIL;
	}
	m_PrevAnimMatrix = XMMatrixIdentity();
	return S_OK;
}

void CDummyObject::Priority_Update(_float fTimeDelta)
{
}

void CDummyObject::Update(_float fTimeDelta)
{
	if (m_pGameInstance->Key_Up(DIK_HOME)) {
		m_pTransformCom->Set_State(STATE::POSITION, XMVectorSet(0.f, 0.f, 0.f, 1.f));
		m_PrevAnimMatrix = XMMatrixIdentity();
	}
	m_pModelCom->Play_Animation(fTimeDelta);

	//_matrix currAnimMatrix = m_pModelCom->Get_BoneMatrix(7);
	//XMMATRIX deltaAnimMatrix = XMMatrixMultiply( XMMatrixInverse(nullptr, m_PrevAnimMatrix), currAnimMatrix );
	m_pModelCom->Set_BoneCombinedTransformationMatrix(7, m_PrevAnimMatrix);
	//_matrix xmmatWorld = XMMatrixMultiply(deltaAnimMatrix, m_pTransformCom->Get_XMWorldMatrix());
	//GUI::DragFloat3("", (_float*)&deltaAnimMatrix.r[3]);
	//m_pTransformCom->Set_State(STATE::POSITION, xmmatWorld.r[3]);

	m_pShadowPos->Get_Component<CTransform>()->Set_State(STATE::POSITION, m_pTransformCom->Get_State(STATE::POSITION));
	//m_PrevAnimMatrix = currAnimMatrix;
}

void CDummyObject::Late_Update(_float fTimeDelta)
{
	Describe_Entity();
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this);
}

HRESULT CDummyObject::Render()
{
	ID3D11RasterizerState* pRsOld = {};
	m_pContext->RSGetState(&pRsOld);
	m_pGameInstance->Set_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_NOCULL_WIREFRAME"));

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

HRESULT CDummyObject::Ready_Shadow()
{
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CDummyCube>(g_iStaticLevel, ENUM_CLASS(LEVEL::OBJECT), LAYER_BACKGROUND, nullptr, this, reinterpret_cast<CGameObject**>(&m_pShadowPos)))) {
		return E_FAIL;
	}
	_float3 temp = { 0.5f, 0.5f, 0.5f };
	m_pShadowPos->Get_Component<CTransform>()->Set_Scale(temp);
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
	m_pModelCom->Describe_Entity();
}
