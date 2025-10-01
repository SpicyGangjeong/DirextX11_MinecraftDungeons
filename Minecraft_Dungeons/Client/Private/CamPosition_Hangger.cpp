#include "pch.h"
#include "CamPosition_Hangger.h"

CCamPosition_Hangger::CCamPosition_Hangger(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CCamPosition(pDevice, pContext)
{
}
CCamPosition_Hangger::CCamPosition_Hangger(const CCamPosition_Hangger& rhs)
	:CCamPosition(rhs)
{
}
void CCamPosition_Hangger::Priority_Update(_float fTimeDelta)
{
}
void CCamPosition_Hangger::Update(_float fTimeDelta)
{
}
void CCamPosition_Hangger::Late_Update(_float fTimeDelta)
{
}
HRESULT CCamPosition_Hangger::Initialize_Prototype()
{
	return S_OK;
}
HRESULT CCamPosition_Hangger::Initialize(void* pArg)
{
	CAMERAPOSITION_HANGGER_DESC* pDesc = static_cast<CAMERAPOSITION_HANGGER_DESC*> (pArg);
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	m_pTransformCom->Set_WorldMatrix(*pDesc->pFixedPosition);
	return S_OK;
}
HRESULT CCamPosition_Hangger::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(nullptr))) {
		return E_FAIL;
	}

	return S_OK;
}
CCamPosition_Hangger* CCamPosition_Hangger::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CCamPosition_Hangger* pInstance = new CCamPosition_Hangger(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CCamPosition_Hangger");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CCamPosition_Hangger* CCamPosition_Hangger::Clone(void* pArg, class CGameObject* pOWner)
{
	CCamPosition_Hangger* pInstance = new CCamPosition_Hangger(*this);
	pInstance->m_pOwner = pOWner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CCamPosition_Hangger");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CCamPosition_Hangger::Free()
{
	__super::Free();
}

HRESULT CCamPosition_Hangger::Bind_ShaderResources()
{
	return S_OK;
}

void CCamPosition_Hangger::Describe_Entity()
{
}
