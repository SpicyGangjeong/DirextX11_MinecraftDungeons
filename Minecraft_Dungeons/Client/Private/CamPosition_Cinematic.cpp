#include "pch.h"
#include "CamPosition_Cinematic.h"

CCamPosition_Cinematic::CCamPosition_Cinematic(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CCamPosition(pDevice, pContext)
{
}
CCamPosition_Cinematic::CCamPosition_Cinematic(const CCamPosition_Cinematic& rhs)
	:CCamPosition(rhs)
{
}
void CCamPosition_Cinematic::Priority_Update(_float fTimeDelta)
{
}
void CCamPosition_Cinematic::Update(_float fTimeDelta)
{
	if (true == m_bLerp) {
		GUI::Text("%f \t CCamPosition_CinematicCCamPosition_CinematicCCamPosition_CinematicCCamPosition_Cinematic", m_fCurrentAccumultatedTime);
		m_fCurrentAccumultatedTime += fTimeDelta;
		_float fRatio = (m_fCurrentAccumultatedTime / m_fMaxAccumulateTime);
		if (fRatio > 1.f) {
			m_bLerp = false;
			fRatio = 1.f;
			m_fCurrentAccumultatedTime = m_fMaxAccumulateTime;
		}
		_float4x4 matResult = {};
		CMyTools::MatrixLerp(fRatio, &m_OriginMatrix, &m_TargetMatrix, matResult);
		m_pTransformCom->Set_WorldMatrix(matResult);
	}
}
void CCamPosition_Cinematic::Late_Update(_float fTimeDelta)
{
}
void CCamPosition_Cinematic::Set_NextTargetMatrix(CAMERAPOSITION_CINEMATIC_DESC& Desc)
{
	m_bLerp = true;
	m_OriginMatrix = *Desc.StartTargetMatrix;
	m_TargetMatrix = *Desc.NextTargetMatrix;
	m_fMaxAccumulateTime = Desc.fMaxAccumulateTime;
	m_fCurrentAccumultatedTime = 0.f;
}
_bool CCamPosition_Cinematic::IsFinishedLerp() {
	return (m_fCurrentAccumultatedTime / m_fMaxAccumulateTime) >= 1.f;
}
HRESULT CCamPosition_Cinematic::Initialize_Prototype()
{
	return S_OK;
}
HRESULT CCamPosition_Cinematic::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	return S_OK;
}
HRESULT CCamPosition_Cinematic::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(nullptr))) {
		return E_FAIL;
	}

	return S_OK;
}
CCamPosition_Cinematic* CCamPosition_Cinematic::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CCamPosition_Cinematic* pInstance = new CCamPosition_Cinematic(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CCamPosition_Cinematic");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
CCamPosition_Cinematic* CCamPosition_Cinematic::Clone(void* pArg, class CGameObject* pOWner)
{
	CCamPosition_Cinematic* pInstance = new CCamPosition_Cinematic(*this);
	pInstance->m_pOwner = pOWner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CCamPosition_Cinematic");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CCamPosition_Cinematic::Free()
{
	__super::Free();
}

HRESULT CCamPosition_Cinematic::Bind_ShaderResources()
{
	return S_OK;
}

void CCamPosition_Cinematic::Describe_Entity()
{
}
