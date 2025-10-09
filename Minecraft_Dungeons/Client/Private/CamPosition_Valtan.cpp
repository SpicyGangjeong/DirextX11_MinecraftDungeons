#include "pch.h"

#include "CamPosition_Valtan.h"


CCamPosition_Valtan::CCamPosition_Valtan(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CCamPosition(pDevice, pContext)
{
}
CCamPosition_Valtan::CCamPosition_Valtan(const CCamPosition_Valtan& rhs)
	:CCamPosition(rhs)
{
}
void CCamPosition_Valtan::Priority_Update(_float fTimeDelta)
{
	_matrix socketMatrix = XMLoadFloat4x4(pSocketMatrix);

	for (int i = 0; i < 3; ++i) {
		socketMatrix.r[i] = XMVector3Normalize(socketMatrix.r[i]);
	}
	m_pTransformCom->Set_WorldMatrix(socketMatrix * XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr()));
}
void CCamPosition_Valtan::Update(_float fTimeDelta)
{
}
void CCamPosition_Valtan::Late_Update(_float fTimeDelta)
{
}
HRESULT CCamPosition_Valtan::Initialize_Prototype()
{
	return S_OK;
}
HRESULT CCamPosition_Valtan::Initialize(void* pArg)
{
	CAMERAPOSITION_VALTAN_DESC* pDesc = static_cast<CAMERAPOSITION_VALTAN_DESC*> (pArg);
	pSocketMatrix = pDesc->pSocketMatrix;
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT CCamPosition_Valtan::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}
CCamPosition_Valtan* CCamPosition_Valtan::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CCamPosition_Valtan* pInstance = new CCamPosition_Valtan(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CCamPosition_Valtan");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CCamPosition_Valtan* CCamPosition_Valtan::Clone(void* pArg, class CGameObject* pOWner)
{
	CCamPosition_Valtan* pInstance = new CCamPosition_Valtan(*this);
	pInstance->m_pOwner = pOWner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CCamPosition_Valtan");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CCamPosition_Valtan::Free()
{
	__super::Free();
}

HRESULT CCamPosition_Valtan::Bind_ShaderResources()
{
	return S_OK;
}

void CCamPosition_Valtan::Describe_Entity()
{
}
