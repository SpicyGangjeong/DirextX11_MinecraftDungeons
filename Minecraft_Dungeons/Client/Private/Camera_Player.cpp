#include "pch.h"
#include "Camera_Player.h"
#include "Shader.h"

CCamera_Player::CCamera_Player(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CCamera(pDevice, pContext)
{
}

CCamera_Player::CCamera_Player(const CCamera_Player& rhs)
	: CCamera(rhs)
{
}

void CCamera_Player::Priority_Update(_float fTimeDelta)
{
}

void CCamera_Player::Update(_float fTimeDelta)
{
	if (m_pGameInstance->Key_Up(DIK_F1)) {
		m_bActive = !m_bActive;
	}
	if (!m_bActive) {
		return;
	}
	if (m_pGameInstance->Key_Up(DIK_BACKSLASH)) {
		m_bMovable = !m_bMovable;
	}
	if (m_bMovable) {
#pragma region Position
		_float fSpeed = 5.5f;
		if (m_pGameInstance->Key_Pressing(DIK_W)) {
			m_pTransformCom->Go_Straight(fTimeDelta * fSpeed);
		}
		if (m_pGameInstance->Key_Pressing(DIK_A)) {
			m_pTransformCom->Go_Left(fTimeDelta * fSpeed);
		}
		if (m_pGameInstance->Key_Pressing(DIK_S)) {
			m_pTransformCom->Go_Backward(fTimeDelta * fSpeed);
		}
		if (m_pGameInstance->Key_Pressing(DIK_D)) {
			m_pTransformCom->Go_Right(fTimeDelta * fSpeed);
		}
		if (m_pGameInstance->Key_Pressing(DIK_SPACE)) {
			m_pTransformCom->Go_Up(fTimeDelta * fSpeed);
		}
		if (m_pGameInstance->Key_Pressing(DIK_C)) {
			m_pTransformCom->Go_Down(fTimeDelta * fSpeed);
		}
		if (m_pGameInstance->Key_Pressing(DIK_TAB)) {
			Set_InitialPos();
		}

#pragma endregion
#pragma region Angle

		_float3	fMove = m_pGameInstance->Get_MouseMove();
		m_pTransformCom->Turn(XMVectorSet(0.f, 1.f, 0.f, 0.f), fTimeDelta * fMove.x * m_fMouseSensor);
		m_pTransformCom->Turn(m_pTransformCom->Get_State(STATE::RIGHT), fTimeDelta * fMove.y * m_fMouseSensor);

#pragma endregion

		if (m_pGameInstance->Mouse_Down(DIM_RBUTTON)) {
			m_pGameInstance->Toggle_MouseCenter();
		}
	}
	else {
		_vector vNewPos = m_pOwner->Get_Component<CTransform>()->Get_State(STATE::POSITION) - m_pTransformCom->Get_State(STATE::LOOK) * 10.f;
		m_pTransformCom->Set_State(STATE::POSITION, vNewPos);
	}
	__super::Bind_Matrices();
}

void CCamera_Player::Late_Update(_float fTimeDelta)
{
}

HRESULT CCamera_Player::Render()
{
	return S_OK;
}

HRESULT CCamera_Player::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CCamera_Player::Initialize(void* pArg)
{
	CAMERA_PLAYER_DESC* pDesc = static_cast<CAMERA_PLAYER_DESC*>(pArg);
	m_fMouseSensor = pDesc->fMouseSensor;

	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	m_bActive = false;
	m_bBind = true;
	m_matInitial = *m_pTransformCom->Get_WorldMatrixPtr();
	return S_OK;
}

HRESULT CCamera_Player::Ready_Components(void* pArg)
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CCamera_Player::Bind_ShaderResources()
{
	return S_OK;
}

void CCamera_Player::Set_InitialPos()
{
	m_pTransformCom->Set_WorldMatrix(m_matInitial);
}

CCamera_Player* CCamera_Player::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CCamera_Player* pInstance = new CCamera_Player(pDevice, pContext);
	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CCamera_Player");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CCamera_Player::Clone(void* pArg, CGameObject* pOwner)
{
	CCamera_Player* pInstance = new CCamera_Player(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CCamera_Player");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CCamera_Player::Free()
{
	__super::Free();
}

void CCamera_Player::Describe_Entity()
{
}
