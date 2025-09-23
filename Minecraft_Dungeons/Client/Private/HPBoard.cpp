#include "pch.h"
#include "HPBoard.h"
#include "GameInstance.h"
#include "Player.h"

CHPBoard::CHPBoard(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CPartObject(pDevice, pContext)
{
}

CHPBoard::CHPBoard(const CHPBoard& rhs)
	: CPartObject(rhs)
{
}

void CHPBoard::Priority_Update(_float fTimeDelta)
{

}

void CHPBoard::Update(_float fTimeDelta)
{
	_float fRatio = m_pUIProgressBar->Get_Ratio((_float)*m_pHpCurrent);
	m_fRealSize = fRatio * 322.f;
	XMStoreFloat4x4(&m_CombinedWorldMatrix,
		XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr()));
}

void CHPBoard::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_CombinedWorldMatrix.m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CHPBoard::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}


	return S_OK;
}

HRESULT CHPBoard::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC DescTransfrom = {};
	DescTransfrom.fRadius = 300.f;
	DescTransfrom.fRotationPerSec = 0.f;
	DescTransfrom.fSpeedPerSec = 0.f;
	if (FAILED(__super::Ready_Components(&DescTransfrom))) {
		return E_FAIL;
	}

	if (FAILED(Add_Component<CVIBuffer_Rect>(g_iStaticLevel,
		&m_pVIBufferCom))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CTexture>(g_iStaticLevel,
		&m_pTextureCom,
		m_pGameInstance->Find_Textures(TEXT("HealthBar"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>(g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(FX_POSTEX)))) {
		return E_FAIL;
	}

	CUIProgressBar::PROGRESSBARDESC UIDesc = {};
	UIDesc.fMax = 322.f;
	UIDesc.fMin = 0.f;
	UIDesc.fValue = (_float)*m_pHpMax;
	m_fRealSize = 322.f;
	if (FAILED(Add_Component<CUIProgressBar>(g_iStaticLevel, &m_pUIProgressBar, &UIDesc))) {
		return E_FAIL;
	}


	return S_OK;
}

HRESULT CHPBoard::Bind_ShaderResources()
{
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matWorld", &m_CombinedWorldMatrix))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matView", m_pGameInstance->Get_Transform_Float4x4(D3DTS::VIEW)))) {
		return E_FAIL;
	}
	if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 0))) {
		return E_FAIL;
	}
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matProj", m_pGameInstance->Get_Transform_Float4x4(D3DTS::PROJ)))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CHPBoard::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CHPBoard::Initialize(void* pArg)
{
	HPBoard_DESC* pDesc = static_cast<HPBoard_DESC*> (pArg);
	m_pHpMax = pDesc->iHpMax;
	m_pHpCurrent = pDesc->iHpCurrent;

	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

CHPBoard* CHPBoard::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CHPBoard* pInstance = new CHPBoard(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CHPBoard");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CHPBoard* CHPBoard::Clone(void* pArg, class CGameObject* pOWner)
{
	CHPBoard* pInstance = new CHPBoard(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CHPBoard");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CHPBoard::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pTextureCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pVIBufferCom);
	SAFE_RELEASE(m_pUIProgressBar);
}

void CHPBoard::Describe_Entity()
{
}
