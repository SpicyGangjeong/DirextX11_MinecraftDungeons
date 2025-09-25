#include "pch.h"
#include "Camera_Player.h"
#include "Shader.h"
#include "InfoInstance.h"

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
	if (m_pGameInstance->Key_Up(DIK_BACKSLASH)) {
		m_bMovable = !m_bMovable;
	}
	if (m_pGameInstance->Mouse_Down(DIM_MBUTTON)) {
		m_pGameInstance->Toggle_MouseCenter();
	}
	if (m_pGameInstance->Mouse_Pressing(DIM_RBUTTON)) {
		CInfoInstance::GetInstance()->PickCells(m_pTransformCom->Get_WorldMatrixInv());
	}
	if (nullptr != m_pTarget) {
		CTransform* pTargetTransform = m_pTarget->Get_Component<CTransform>();
		if (m_bMovable) {
#pragma region Position
			_float3	fMove = m_pGameInstance->Get_MouseMove();
			if (m_pGameInstance->Mouse_Moving()) {
				_float fSpeed = 3.5f;
				if (fabsf(fMove.x) > 0) {
					m_pTransformCom->Go_Left(fTimeDelta * fMove.x * m_fMouseSensor * fSpeed);
				}
				if (fabsf(fMove.y) > 0) {
					m_pTransformCom->Go_Up(fTimeDelta * fMove.y * m_fMouseSensor * fSpeed);
				}
				if (fabsf(fMove.z) > 0) {
					m_pTransformCom->Go_Straight(fTimeDelta * fMove.z * m_fMouseSensor * fSpeed);
				}
			}
#pragma endregion
			m_pTransformCom->LookAt(pTargetTransform->Get_State(STATE::POSITION));
		}
		else {
			m_pTransformCom->Set_State(STATE::POSITION, pTargetTransform->Get_State(STATE::POSITION));
			m_pTransformCom->Rotation(XMConvertToRadians(60.f), 0.f, 0.f);
			m_pTransformCom->Set_State(STATE::POSITION, m_pTransformCom->Get_State(STATE::POSITION) - m_pTransformCom->Get_State(STATE::LOOK) * m_fDistance);
		}
		if (m_pTarget->isDead()) {
			SAFE_RELEASE(m_pTarget);
			m_pTarget = nullptr;
		}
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
	m_pTarget = pDesc->pTarget;
	m_fDistance = pDesc->fDistance;
	SAFE_ADDREF(m_pTarget);

	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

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
	SAFE_RELEASE(m_pTarget);
}

void CCamera_Player::Describe_Entity()
{
}
