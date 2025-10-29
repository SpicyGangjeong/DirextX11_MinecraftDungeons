#include "pch.h"
#include "DummyPlayer.h"
#include "InfoInstance.h"
#include "PlayerInfo.h"


CDummyPlayer::CDummyPlayer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CDummyPlayer::CDummyPlayer(const CDummyPlayer& rhs)
	: CGameObject(rhs)
{
}

HRESULT CDummyPlayer::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CDummyPlayer::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

void CDummyPlayer::Priority_Update(_float fTimeDelta)
{

}

void CDummyPlayer::Update(_float fTimeDelta)
{
}

void CDummyPlayer::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CDummyPlayer::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}

	//_uint		iNumMeshes = m_pModelCom->Get_NumMeshes();

	//for (size_t i = 0; i < iNumMeshes; i++)
	//{
	//	if (FAILED(m_pModelCom->Bind_Material((_uint)i, m_pShaderCom, "g_DiffuseTexture", aiTextureType_DIFFUSE, 0))) {
	//		return E_FAIL;
	//	}
	//	//if (FAILED(m_pModelCom->Bind_Material(i, m_pShaderCom, "g_DiffuseTexture", aiTextureType_DIFFUSE, 0))){
	//	//	return E_FAIL;
	//	//}

	//	if (FAILED(m_pShaderCom->Begin(0))) {
	//		return E_FAIL;
	//	}


	//	if (FAILED(m_pModelCom->Render((_uint)i))) {
	//		return E_FAIL;
	//	}
	//}

	return S_OK;
}

HRESULT CDummyPlayer::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	///* Com_Model */
	//if (FAILED(Add_Component<CModel>("Main_CModel", g_iStaticLevel,
	//	&m_pModelCom,
	//	m_pGameInstance->Find_Model_Desc(TEXT("Desc_AssassinArmor"))))) {
	//	return E_FAIL;
	//}

	///* Com_Shader */
	//if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
	//	&m_pShaderCom,
	//	m_pGameInstance->Find_Shader_Effects(TEXT("FX_MESH"))))) {
	//	return E_FAIL;
	//}

	return S_OK;
}

HRESULT CDummyPlayer::Bind_ShaderResources()
{
	//if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld"))) {
	//	return E_FAIL;
	//}
	//if (FAILED(m_pShaderCom->Bind_Matrix("g_matView", m_pGameInstance->Get_Transform_Float4x4(D3DTS::VIEW)))) {
	//	return E_FAIL;
	//}
	//if (FAILED(m_pShaderCom->Bind_Matrix("g_matProj", m_pGameInstance->Get_Transform_Float4x4(D3DTS::PROJ)))) {
	//	return E_FAIL;
	//}
	return S_OK;
}

CDummyPlayer* CDummyPlayer::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CDummyPlayer* pInstance = new CDummyPlayer(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CDummyPlayer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CDummyPlayer::Clone(void* pArg, CGameObject* pOwner)
{
	CDummyPlayer* pInstance = new CDummyPlayer(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CDummyPlayer");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CDummyPlayer::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CDummyPlayer::Describe_Entity()
{
}
