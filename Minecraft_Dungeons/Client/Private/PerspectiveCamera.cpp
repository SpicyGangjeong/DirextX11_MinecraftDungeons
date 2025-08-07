#include "pch.h"
#include "PerspectiveCamera.h"
#include "Shader.h"

CPerspectiveCamera::CPerspectiveCamera(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : CCamera(pDevice, pContext)
{
}

CPerspectiveCamera::CPerspectiveCamera(const CPerspectiveCamera& rhs)
    : CCamera(rhs)
{
}

void CPerspectiveCamera::Priority_Update(_float fTimeDelta)
{
}

void CPerspectiveCamera::Update(_float fTimeDelta)
{
#pragma region Position
	if (m_bMouseMove) {
		if (m_pGameInstance->Key_Pressing('W')) {
			m_pTransformCom->Go_Straight(fTimeDelta * 1.5f);
		}
		if (m_pGameInstance->Key_Pressing('A')) {
			m_pTransformCom->Go_Left(fTimeDelta * 1.5f);
		}
		if (m_pGameInstance->Key_Pressing('S')) {
			m_pTransformCom->Go_Backward(fTimeDelta * 1.5f);
		}
		if (m_pGameInstance->Key_Pressing('D')) {
			m_pTransformCom->Go_Right(fTimeDelta * 1.5f);
		}
		if (m_pGameInstance->Key_Pressing(DIK_SPACE)) {
			m_pTransformCom->Go_Up(fTimeDelta * 1.5f);
		}
		if (m_pGameInstance->Key_Pressing('C')) {
			m_pTransformCom->Go_Down(fTimeDelta * 1.5f);
		}
	}

#pragma endregion
#pragma region Angle

	_float3	fMove = m_pGameInstance->Get_MouseMove();
	_float3 vUp = _float3(0.f, 1.f, 0.f);
	m_pTransformCom->Turn(XMLoadFloat3(&vUp), fTimeDelta * fMove.x * m_fSensor);
	m_pTransformCom->Turn(m_pTransformCom->Get_State(STATE::RIGHT), fTimeDelta * fMove.y * m_fSensor);

#pragma endregion
}

void CPerspectiveCamera::Late_Update(_float fTimeDelta)
{
	m_pGameInstance->Add_RenderGroup(RENDER::PRIORITY, this);
}

HRESULT CPerspectiveCamera::Render()
{
	if (FAILED(Bind_ShaderResources()))
		return E_FAIL;

	if (FAILED(m_pShaderCom->Begin(0)))
		return E_FAIL;

	return S_OK;
}

HRESULT CPerspectiveCamera::Initialize_Prototype()
{
    return S_OK;
}

HRESULT CPerspectiveCamera::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
    return S_OK;
}

HRESULT CPerspectiveCamera::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Add_Component<CShader>(ENUM_CLASS(LEVEL::STATIC), &m_pShaderCom, 
		m_pGameInstance->Find_Effects(TEXT("FX_POSTEX"))))) {
		return E_FAIL;
	}
    return S_OK;
}

HRESULT CPerspectiveCamera::Bind_ShaderResources()
{	
	/*m_pShaderCom->Bind_Matrix("g_WorldMatrix", );*/
	if (FAILED(m_pTransformCom->Bind_ShaderResource(m_pShaderCom, "g_matWorld")))
		return E_FAIL;

	_float4x4			ViewMatrix, ProjMatrix;

	XMStoreFloat4x4(&ViewMatrix, XMMatrixLookAtLH(XMVectorSet(0.f, 20.f, -20.f, 1.f), XMVectorSet(0.f, 0.f, 0.f, 1.f), XMVectorSet(0.f, 1.f, 0.f, 0.f)));
	XMStoreFloat4x4(&ProjMatrix, XMMatrixPerspectiveFovLH(XMConvertToRadians(60.0f), static_cast<_float>(g_iWinSizeX) / g_iWinSizeY, 0.1f, 1000.f));


	if (FAILED(m_pShaderCom->Bind_Matrix("g_matView", &ViewMatrix)))
		return E_FAIL;
	if (FAILED(m_pShaderCom->Bind_Matrix("g_matProj", &ProjMatrix)))
		return E_FAIL;

	return S_OK;
}

CPerspectiveCamera* CPerspectiveCamera::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext) 
{
	CPerspectiveCamera* pInstance = new CPerspectiveCamera(pDevice, pContext);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CPerspectiveCamera");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CPerspectiveCamera::Clone(void* pArg, CGameObject* pOwner)
{
	CPerspectiveCamera* pInstance = new CPerspectiveCamera(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CPerspectiveCamera");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CPerspectiveCamera::Free()
{
    __super::Free();
	SAFE_RELEASE(m_pShaderCom);
}

void CPerspectiveCamera::Describe_Entity()
{
}
