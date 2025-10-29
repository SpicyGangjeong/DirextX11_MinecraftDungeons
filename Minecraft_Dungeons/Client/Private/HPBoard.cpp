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
	{
		_matrix socketMatrix = XMLoadFloat4x4(m_pSocketMatrix);

		for (int i = 0; i < 3; ++i) {
			socketMatrix.r[i] = XMVector3Normalize(socketMatrix.r[i]);
		}
		_matrix matCombined = XMLoadFloat4x4(m_pTransformCom->Get_WorldMatrixPtr()) * socketMatrix * XMLoadFloat4x4(m_pParentTransformCom->Get_WorldMatrixPtr());
		// XMStoreFloat4x4(&m_CombinedWorldMatrix, matCombined);

		_vector vScale, vRotq, vTrans;
		XMMatrixDecompose(&vScale, &vRotq, &vTrans, matCombined);

		_vector vAt = XMLoadFloat4(m_pGameInstance->Get_CamPosition());
		
		_vector vLook = -(vAt - vTrans);
		_vector vRight = XMVector3Cross(XMVectorSet(0.f, 1.f, 0.f, 0.f), vLook);
		_vector vUp = XMVector3Cross(vLook, vRight);

		vLook  = XMVector3Normalize(vLook);
		vRight  = XMVector3Normalize(vRight);
		vUp  = XMVector3Normalize(vUp);
		_matrix matRT = {
			XMVectorSetW(vRight, 0.f),
			XMVectorSetW(vUp, 0.f),
			XMVectorSetW(vLook, 0.f),
			XMVectorSetW(vTrans, 1.f),
		};
		XMStoreFloat4x4(&m_CombinedWorldMatrix, XMMatrixScalingFromVector(vScale) * matRT);
	}

	_float fRatio = m_pUIProgressBar->Get_Ratio((_float)*m_pHpCurrent);
	m_matSub = m_CombinedWorldMatrix;
	for (int i = 0; i < 3; ++i) {
		m_matSub.m[0][i] *= fRatio * (m_fRatioX); // 에셋 가로비율
		m_matSub.m[1][i] *= (m_fRatioY);// 에셋 세로비율
	}
	_vector vTranslation = XMLoadFloat4(reinterpret_cast<const _float4*>(&m_matSub.m[3]));
	_vector vRight = XMLoadFloat4(reinterpret_cast<const _float4*>(&m_CombinedWorldMatrix.m[0]));

	XMStoreFloat4(reinterpret_cast<_float4*>(m_matSub.m[3]), vTranslation - (0.5f * (1 - fRatio)* (m_fRatioX) * vRight)); // 에셋가로비율 및 좌로정렬 적용
	XMStoreFloat4(reinterpret_cast<_float4*>(m_matSub.m[3]), XMLoadFloat4(reinterpret_cast<const _float4*>(&m_matSub.m[3])) - 0.01f * XMLoadFloat4(reinterpret_cast<const _float4*>(&m_matSub.m[2])));
}


void CHPBoard::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_CombinedWorldMatrix.m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::NONLIGHT, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CHPBoard::Render()
{

	{ // 백그라운드
		if (FAILED(m_pShaderCom->Bind_Matrix("g_matWorld", &m_CombinedWorldMatrix))) {
			return E_FAIL;
		}
		if (FAILED(m_pShaderCom->Bind_Matrix("g_matView", m_pGameInstance->Get_Transform_Float4x4(D3DTS::VIEW)))) {
			return E_FAIL;
		}
		if (FAILED(m_pShaderCom->Bind_Matrix("g_matProj", m_pGameInstance->Get_Transform_Float4x4(D3DTS::PROJ)))) {
			return E_FAIL;
		}
		if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
			return E_FAIL;
		}
		if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 3))) {
			return E_FAIL;
		}
		if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_MESH::DEFAULT)))) {
			return E_FAIL;
		}
		if (FAILED(m_pVIBufferCom->Bind_Resources())) {
			return E_FAIL;
		}
		if (FAILED(m_pVIBufferCom->Render())) {
			return E_FAIL;
		}
	}

	{ // 체력게이지
		if (FAILED(m_pTextureCom->Bind_ShaderResource(m_pShaderCom, "g_Texture", 4))) {
			return E_FAIL;
		}
		if (FAILED(m_pShaderCom->Bind_Matrix("g_matWorld", &m_matSub))) {
			return E_FAIL;
		}
		if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
			return E_FAIL;
		}
		if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_POSTEX::DEFAULT)))) {
			return E_FAIL;
		}
		if (FAILED(m_pVIBufferCom->Bind_Resources())) {
			return E_FAIL;
		}
		if (FAILED(m_pVIBufferCom->Render())) {
			return E_FAIL;
		}
	}
	return S_OK;
}

HRESULT CHPBoard::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC DescTransfrom = {};
	DescTransfrom.fRadius = 30.f;
	DescTransfrom.fRotationPerSec = 0.f;
	DescTransfrom.fSpeedPerSec = 0.f;
	if (FAILED(__super::Ready_Components(&DescTransfrom))) {
		return E_FAIL;
	}

	if (FAILED(Add_Component<CVIBuffer_Rect>("Main_CVIBuffer_Rect", g_iStaticLevel,
		&m_pVIBufferCom))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CTexture>("Main_CTexture", g_iStaticLevel,
		&m_pTextureCom,
		m_pGameInstance->Find_Textures(TEXT("HealthBar"))))) {
		return E_FAIL;
	}
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_POSTEX)))) {
		return E_FAIL;
	}

	CUIProgressBar::PROGRESSBARDESC UIDesc = {};
	UIDesc.fMax = (_float)*m_pHpMax;
	UIDesc.fMin = 0.f;
	UIDesc.fValue = (_float)*m_pHpCurrent;
	if (FAILED(Add_Component<CUIProgressBar>("Main_CUIProgressBar", g_iStaticLevel, &m_pUIProgressBar, &UIDesc))) {
		return E_FAIL;
	}


	return S_OK;
}

HRESULT CHPBoard::Bind_ShaderResources()
{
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
	m_pSocketMatrix = pDesc->pSocketMatrix;
	m_fRatioX = pDesc->fRatioX;
	m_fRatioY = pDesc->fRatioY;

	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSet(0.f, 1.f, 0.f, 1.f));
	_float3 vScale = { 1.f, 0.25f, 1.f };
	m_pTransformCom->Set_Scale(vScale);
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
