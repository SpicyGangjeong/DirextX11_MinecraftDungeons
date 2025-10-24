#include "pch.h"
#include "Body_CapturePart.h"
#include "GameInstance.h"
#include "InfoInstance.h"
#include "PlayerInfo.h"
#include "Player.h"

CBody_CapturePart::CBody_CapturePart(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPartObject(pDevice, pContext)
{
}

CBody_CapturePart::CBody_CapturePart(const CBody_CapturePart& rhs)
	: CPartObject(rhs)
{
}

HRESULT CBody_CapturePart::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CBody_CapturePart::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

void CBody_CapturePart::Priority_Update(_float fTimeDelta)
{
	m_bIsRenderable = false;
}

void CBody_CapturePart::Update(_float fTimeDelta)
{
	XMStoreFloat4x4(&m_CombinedWorldMatrix,
		XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr()));

}

void CBody_CapturePart::Late_Update(_float fTimeDelta)
{
	if (true == m_bIsRenderable) {
		_float4* vPos = (_float4*)(m_CombinedWorldMatrix.m[3]);
		m_pGameInstance->Add_RenderGroup(RENDER::BLEND , this, *vPos, m_pTransformCom->Get_Radius());
	}
	if (FAILED(m_pModelCom->Update_Capture(fTimeDelta))) {
		return;
	}

}

HRESULT CBody_CapturePart::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	if (FAILED(m_pModelCom->Render(m_pShaderCom))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CBody_CapturePart::Capture_Model(_float fTimeDelta, CModel* pModel, const _float4x4* matCombinedTransform)
{
	if (FAILED(m_pModelCom->Capture_Model(pModel, *matCombinedTransform))) {
		return E_FAIL;
	}
	return S_OK;
}

void CBody_CapturePart::Set_Renderable()
{
	m_bIsRenderable = true;
}


HRESULT CBody_CapturePart::Ready_Components(void* pArg)
{
	Body_CapturePart_DESC* pDesc = static_cast<Body_CapturePart_DESC*> (pArg);
	m_pParentState = pDesc->pParentState;
	m_pStance = pDesc->pStance;
	{
		CTransform::TRANSFORM_DESC DescTransfrom = {};
		DescTransfrom.fRadius = 30.f;
		DescTransfrom.fRotationPerSec = 0.f;
		DescTransfrom.fSpeedPerSec = 0.f;
		if (FAILED(__super::Ready_Components(&DescTransfrom))) {
			return E_FAIL;
		}
	}
	{
		CModel_Capture::MODELCAPTURE_DESC Desc = {};
		Desc.fMaxCaptureLifeTime = pDesc->fCaptureLifeTime;
		Desc.pMeshes = pDesc->pMeshes;
		Desc.iShaderPass = (MODEL::NONANIM == pDesc->eType) ? ENUM_CLASS(SHADER_PASS_MESH::CAPTURE) : ENUM_CLASS(SHADER_PASS_ANIM::CAPTURE);
		if (FAILED(Add_Component<CModel_Capture>("Main_CModel_Capture", g_iStaticLevel,
			static_cast<CModel_Capture**>(&m_pModelCom), &Desc))) {
			return E_FAIL;
		}
	}
	if (FAILED(m_pGameInstance->Load_SRV("../Bin/Resources/Effect/Diffuse/flame_Purple.png", &m_pSRV))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		static_cast<CShader**>(&m_pShaderCom), 
		( MODEL::NONANIM == pDesc->eType ) ? 
		m_pGameInstance->Find_Shader_Effects(FX_MESH) : 
		m_pGameInstance->Find_Shader_Effects(FX_ANIMMESH))
		)) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CBody_CapturePart::Bind_ShaderResources()
{
	if (FAILED(m_pShaderCom->Bind_SRV("g_DiffuseTexture", m_pSRV))) {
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

CBody_CapturePart* CBody_CapturePart::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CBody_CapturePart* pInstance = new CBody_CapturePart(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CBody_CapturePart");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CBody_CapturePart* CBody_CapturePart::Clone(void* pArg, class CGameObject* pOWner)
{
	CBody_CapturePart* pInstance = new CBody_CapturePart(*this);
	pInstance->m_pOwner = pOWner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CBody_CapturePart");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CBody_CapturePart::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pSRV);
	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CBody_CapturePart::Describe_Entity()
{
}
