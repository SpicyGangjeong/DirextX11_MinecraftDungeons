#include "pch.h"
#include "NaviCell.h"

#include "GameInstance.h"


CNaviCell::CNaviCell(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CNaviCell::CNaviCell(const CNaviCell& rhs)
	: CGameObject(rhs)
{
}

HRESULT CNaviCell::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CNaviCell::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg)))
		return E_FAIL;

	if (FAILED(Ready_Components(pArg)))
		return E_FAIL;


	return S_OK;
}

void CNaviCell::Priority_Update(_float fTimeDelta)
{

}

void CNaviCell::Update(_float fTimeDelta)
{
}

void CNaviCell::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CNaviCell::Render()
{
	return S_OK;
}

HRESULT CNaviCell::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC DescTransfrom = {};
	DescTransfrom.fRadius = 3.f;
	DescTransfrom.fRotationPerSec = 0.f;
	DescTransfrom.fSpeedPerSec = 0.f;

	if (FAILED(__super::Ready_Components(&DescTransfrom))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>(g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(FX_MESH)))) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CNaviCell::Bind_ShaderResources()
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

void CNaviCell::Spread_Dead()
{

}

CNaviCell* CNaviCell::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CNaviCell* pInstance = new CNaviCell(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CNaviCell");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CNaviCell::Clone(void* pArg, CGameObject* pOwner)
{
	CNaviCell* pInstance = new CNaviCell(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CNaviCell");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CNaviCell::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pVIBufferCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CNaviCell::Describe_Entity()
{
}
