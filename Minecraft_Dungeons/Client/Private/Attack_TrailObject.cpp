#include "pch.h"
#include "Attack_TrailObject.h"
#include "GameInstance.h"
#include "Player.h"
#include "FSMPart.h"
#include "State_Player.h"

CAttack_TrailObject::CAttack_TrailObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject(pDevice, pContext)
{
}

CAttack_TrailObject::CAttack_TrailObject(const CAttack_TrailObject& rhs)
	: CGameObject(rhs)
{
}

HRESULT CAttack_TrailObject::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CAttack_TrailObject::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	TRAILDESC* pDesc = static_cast<TRAILDESC*>(pArg);
	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&pDesc->vPos), 1.f));
	pDesc->iIndexDiffuseTexture;
	m_iIndexDiffuseTexture = pDesc->iIndexDiffuseTexture;
	m_iIndexMaskingTexture = pDesc->iIndexMaskingTexture;

	return S_OK;
}

void CAttack_TrailObject::Priority_Update(_float fTimeDelta)
{
	m_bMatrixPushed = false;
}

void CAttack_TrailObject::Update(_float fTimeDelta)
{
}

void CAttack_TrailObject::Late_Update(_float fTimeDelta)
{
	if (true == m_bMatrixPushed) {
		_float4 vPos = {};
		XMStoreFloat4(&vPos, m_pTransformCom->Get_State(STATE::POSITION));
		m_pGameInstance->Add_RenderGroup(RENDER::BLEND, this, vPos, m_pTransformCom->Get_Radius());
	}
	else if (false == m_pTrailCom->IsRenderable()){ // 추가가 안된 프레임인데 렌더링도 끝났을 경우
		m_bDead = true;
	}
}

HRESULT CAttack_TrailObject::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	if (FAILED(m_pTrailShaderCom->Begin(ENUM_CLASS(SHADER_PASS_POSTEX::TRAIL)))) {
		return E_FAIL;
	}
	if (FAILED(m_pTrailCom->Render())) {
		return E_FAIL;
	}

	return S_OK;
}
HRESULT CAttack_TrailObject::Render_Shadow()
{
	return S_OK;
}

void CAttack_TrailObject::Push_NextMatrix(_fmatrix matNext)
{
	m_bMatrixPushed = true;
	m_pTrailCom->Update_Trail(matNext, true);
}


HRESULT CAttack_TrailObject::Ready_Components(void* pArg)
{
	TRAILDESC* pDesc = static_cast<TRAILDESC*>(pArg);

	CTransform::TRANSFORM_DESC DescTransfrom = {};
	DescTransfrom.fRadius = 30.f;
	DescTransfrom.fRotationPerSec = 0.f;
	DescTransfrom.fSpeedPerSec = 0.f;
	if (FAILED(__super::Ready_Components(&DescTransfrom))) {
		return E_FAIL;
	}
	/* Com_Trail */
	CTrail::TRAILHIGHLOW Desc{};
	Desc.vHigh = pDesc->vTrailHigh;
	Desc.vLow = pDesc->vTrailLow;

	if (FAILED(Add_Component<CTrail>("Main_CTrail", g_iStaticLevel, &m_pTrailCom, &Desc))) {
		return E_FAIL;
	}
	/* Com_Shader */
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pTrailShaderCom, m_pGameInstance->Find_Shader_Effects(FX_POSTEX)))) {
		return E_FAIL;
	}
	/* Com_Texture */
	if (FAILED(Add_Component<CTexture>("Main_CTexture", g_iStaticLevel,
		&m_pTextureCom, m_pGameInstance->Find_Textures(TEXT("Trail"))))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CAttack_TrailObject::Bind_ShaderResources()
{
	_float4x4 matIdentity = {}; XMStoreFloat4x4(&matIdentity, XMMatrixIdentity());
	if (FAILED(m_pTrailShaderCom->Bind_Matrix("g_matWorld", &matIdentity))) {
		return E_FAIL;
	}
	if (FAILED(m_pTrailShaderCom->Bind_Matrix("g_matView", m_pGameInstance->Get_Transform_Float4x4(D3DTS::VIEW)))) {
		return E_FAIL;
	}
	if (FAILED(m_pTrailShaderCom->Bind_Matrix("g_matProj", m_pGameInstance->Get_Transform_Float4x4(D3DTS::PROJ)))) {
		return E_FAIL;
	}
	//if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pTrailShaderCom, "g_DiffuseTexture", 1))) {
	//	return E_FAIL;
	//}
	//GUI::ImageButton("##1d", m_pTextureCom->Get_SRV(0), { 60.f, 60.f });
	//GUI::ImageButton("##0d", m_pTextureCom->Get_SRV(1), { 60.f, 60.f });
	//GUI::ImageButton("##2d", m_pTextureCom->Get_SRV(2), { 60.f, 60.f });
	//if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pTrailShaderCom, "g_MaskingTexture", 1))) {
	//	return E_FAIL;
	//}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pTrailShaderCom, "g_DiffuseTexture", m_iIndexDiffuseTexture))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pTrailShaderCom, "g_MaskingTexture", m_iIndexMaskingTexture))) {
		return E_FAIL;
	}
	return S_OK;
}

CAttack_TrailObject* CAttack_TrailObject::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CAttack_TrailObject* pInstance = new CAttack_TrailObject(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CAttack_TrailObject");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CAttack_TrailObject* CAttack_TrailObject::Clone(void* pArg, class CGameObject* pOwner)
{
	CAttack_TrailObject* pInstance = new CAttack_TrailObject(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CAttack_TrailObject");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CAttack_TrailObject::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTrailCom);
	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pTrailShaderCom);
}

void CAttack_TrailObject::Describe_Entity()
{
}
