#include "pch.h"
#include "Body_Reaper.h"
#include "GameInstance.h"
#include "Player.h"

CBody_Reaper::CBody_Reaper(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPartObject(pDevice, pContext)
{
}

CBody_Reaper::CBody_Reaper(const CBody_Reaper& rhs)
	: CPartObject(rhs)
{
}

_bool CBody_Reaper::isFinish_Att()
{
	if (*m_pParentState & CPlayer::STATE_ATTACK) {
		return m_isAnimFinish;
	}
	return false;
}

HRESULT CBody_Reaper::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CBody_Reaper::Initialize(void* pArg)
{
	Body_Reaper_DESC* pDesc = static_cast<Body_Reaper_DESC*> (pArg);

	m_pParentState = pDesc->pParentState;

	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	m_pModelCom->Change_AnimationIndex(3, true, 0.25f);

	return S_OK;
}

void CBody_Reaper::Priority_Update(_float fTimeDelta)
{
}

void CBody_Reaper::Update(_float fTimeDelta)
{
	if (*m_pParentState & CPlayer::STATE_IDLE)
		m_pModelCom->Change_AnimationIndex(3, true, 0.25f);

	if (*m_pParentState & CPlayer::STATE_WALK)
		m_pModelCom->Change_AnimationIndex(4, true, 0.25f);

	if (*m_pParentState & CPlayer::STATE_ATTACK)
		m_pModelCom->Change_AnimationIndex(0, false, 0.25f);

	m_isAnimFinish = m_pModelCom->Play_Animation(fTimeDelta);

	XMStoreFloat4x4(&m_CombinedWorldMatrix,
		XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) 
		* XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr()));
}

void CBody_Reaper::Late_Update(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this);
}

HRESULT CBody_Reaper::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;




	_uint		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (_uint i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_BoneMatrices(i, m_pShaderCom, "g_BoneMatrices")))
			return E_FAIL;

		if (FAILED(m_pModelCom->Bind_Material(i, m_pShaderCom, "g_DiffuseTexture", aiTextureType_DIFFUSE, 0)))
			return E_FAIL;
		/*if (FAILED(m_pModelCom->Bind_Material(i, m_pShaderCom, "g_DiffuseTexture", aiTextureType_DIFFUSE, 0)))
			return E_FAIL;*/

		if (FAILED(m_pShaderCom->Begin(0)))
			return E_FAIL;


		if (FAILED(m_pModelCom->Render(i)))
			return E_FAIL;
	}


	return S_OK;
}

HRESULT CBody_Reaper::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}


	/* Com_Model */
	if (FAILED(Add_Component<CModel>(g_iStaticLevel, 
		static_cast<CModel**>(&m_pModelCom), m_pGameInstance->Find_Model_Desc(TEXT("Desc_Reaper"))))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>(g_iStaticLevel, 
		static_cast<CShader**>(&m_pShaderCom), m_pGameInstance->Find_Effects(FX_ANIMMESH)))) {
		return E_FAIL;
	}

	return S_OK;
	return S_OK;
}

HRESULT CBody_Reaper::Bind_ShaderResources()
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

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CBody_Reaper");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CBody_Reaper::Free()
{
}

void CBody_Reaper::Describe_Entity()
{
}
