#include "pch.h"
#include "Portal.h"
#include "HitBox.h"
#include "Marker.h"
#include "EffectGroup_Portal.h"

CPortal::CPortal(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CGameObject(pDevice, pContext)
{
}

CPortal::CPortal(const CPortal& rhs)
	:CGameObject(rhs)
{
}

void CPortal::Priority_Update(_float fTimeDelta)
{
}

void CPortal::Update(_float fTimeDelta)
{

	_uint iSound = SOUND::SD_KIND::PORTAL_ACTIVEIDLE00 + m_pGameInstance->Random_Int(0, 0);
	m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, false);

	//GUI::Begin("Portal_Light");
	//GUI::SliderFloat("fRange", (_float*)&m_LightDesc.fRange, 0.f, 30.f);
	//GUI::SliderFloat4("vDiffuse", (_float*)&m_LightDesc.vDiffuse, 0.f, 1.f);
	//GUI::SliderFloat4("vAmbient", (_float*)&m_LightDesc.vAmbient, 0.f, 1.f);
	//GUI::SliderFloat4("vSpecular", (_float*)&m_LightDesc.vSpecular, 0.f, 1.f);
	//GUI::SliderFloat3("vPosition", (_float*)&m_vLightPos, -10.f, 10.f);
	//XMStoreFloat4(&m_LightDesc.vPosition, m_pTransformCom->Get_State(STATE::POSITION) + XMLoadFloat3(&m_vLightPos));
	//GUI::End();
	//if (FAILED(m_pGameInstance->Off_Light(CURRENT_LEVEL, TEXT("Portal_Light")))) {
	//	return ;
	//}
	//if (FAILED(m_pGameInstance->On_Light(CURRENT_LEVEL, TEXT("Portal_Light"), m_LightDesc, nullptr))) {
	//	return;
	//}
}

void CPortal::Late_Update(_float fTimeDelta)
{
}

HRESULT CPortal::Bind_ShaderResources()
{
	return S_OK;
}

HRESULT CPortal::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CPortal::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}



	m_LightDesc.eType = LIGHT::POINT;
	m_LightDesc.vDiffuse = CMyTools::ColorRGBA_HEXtoFLOAT4(0x31c1e700); // CMyTools::ColorRGBA_HEXtoFLOAT4(0x31c1e700)
	m_LightDesc.vAmbient = CMyTools::ColorRGBA_HEXtoFLOAT4(0x31c1e700);
	m_LightDesc.vSpecular = _float4(1.f, 1.f, 1.f, 1.f);
	m_LightDesc.fRange = 20.f;
	XMStoreFloat4(&m_LightDesc.vPosition, m_pTransformCom->Get_State(STATE::POSITION) + XMVectorSet(0.f, 0.4f, 0.f, 0.f));

	if (FAILED(m_pGameInstance->On_Light(CURRENT_LEVEL, TEXT("Portal_Light"), m_LightDesc, nullptr))) {
		return E_FAIL;
	}

	_uint iSound = SOUND::SD_KIND::PORTAL_ACTIVATE00 + m_pGameInstance->Random_Int(0, 0);
	m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::EFFECT, false, false);
	return S_OK;
}
HRESULT CPortal::Ready_Components(void* pArg)
{
	{
		CTransform::TRANSFORM_DESC Desc{};
		Desc.fRotationPerSec = XMConvertToRadians(180.0f);
		Desc.fSpeedPerSec = 10.f;
		Desc.fRadius = 10.f;

		if (FAILED(__super::Ready_Components(&Desc))) {
			return E_FAIL;
		}
	}
	{
		CMarker::MARKER_PARSE_DESC* pDesc = static_cast<CMarker::MARKER_PARSE_DESC*>(pArg);

		_fmatrix WorldMatrix = XMMatrixAffineTransformation(XMLoadFloat3(&pDesc->vScale), XMVectorZero(),
			XMQuaternionRotationRollPitchYawFromVector(XMLoadFloat3(&pDesc->vRotationRPYVector)), XMLoadFloat3(&pDesc->vTranslation));
		m_pTransformCom->Set_WorldMatrix(WorldMatrix);
	}
	CreatePortalHitBox();
	return S_OK;
}
void CPortal::CreatePortalHitBox()
{
	CHitBox::HITBOX_DESC HitBoxDesc = {};
	HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::NEUTRAL_HITBOX);
	HitBoxDesc.pInfo.pCaster = this;
	HitBoxDesc.pInfo.fDamage = 0.f;
	HitBoxDesc.pInfo.fDuration = FLT_MAX;
	HitBoxDesc.pInfo.fSpeed = 0.f;
	HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
	HitBoxDesc.pInfo.vDeltaDirection = { 0.f, 0.f, 0.f };
	HitBoxDesc.pInfo.u64DamageType = {};
	XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransformCom->Get_XMWorldMatrix());
	CBounding_AABB::BOUNDING_AABB_DESC* AABBDesc = new CBounding_AABB::BOUNDING_AABB_DESC();
	AABBDesc->eType = COLLIDER::AABB;
	AABBDesc->vSize = { 2.f, 1.f, 2.f };
	AABBDesc->vCenter = { 0.f, AABBDesc->vSize.y * 0.5f, 0.f };
	HitBoxDesc.pBoundingDesc = AABBDesc;

	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, NEXT_LEVEL, LAYER_HITBOX, &HitBoxDesc, this))) {
		assert(false);
	}
	Safe_Delete(AABBDesc);
	HitBoxDesc.pBoundingDesc = nullptr;

	CreateEffect();
}
void CPortal::CreateEffect()
{
	CEffectGroup::EFFECTGROUP_DESC Desc = {};
	Desc.vScale = { 1.f, 1.f, 1.f };
	XMStoreFloat3(&Desc.vEulerRadian, m_pTransformCom->Get_RollPitchYawVector());
	XMStoreFloat3(&Desc.vTranslation, m_pTransformCom->Get_State(STATE::POSITION) + XMVectorSet(0.f, 0.01f, 0.f, 0.f));
	Desc.fAnimDuration = Desc.fMaximumLifeTime = FLT_MAX;
	Desc.fPlaySpeed = 1.f;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_Portal>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc, nullptr, (CGameObject**)&m_pEffect))) {
		assert(false);
	}
	SAFE_ADDREF(m_pEffect);
}
void CPortal::Warp_To()
{
}
HRESULT CPortal::Render()
{
	return S_OK;
}

void CPortal::OnCollision(CGameObject* pOther)
{
}

void CPortal::OnHit(CGameObject* pOther, CGameObject* pCaller)
{
	if (pOther->GetCollisionID() == ENUM_CLASS(COLLIDABLEOBJECT::PLAYER)) {
		_uint iSound = SOUND::SD_KIND::PORTAL_DENIED00 + m_pGameInstance->Random_Int(0, 3);
		m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, false);
		m_pGameInstance->Set_LevelToChange();
	}
	else {
		CreatePortalHitBox();
	}
}
CPortal* CPortal::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CPortal* pInstance = new CPortal(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CPortal");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CPortal::Clone(void* pArg, CGameObject* pOwner)
{
	CPortal* pInstance = new CPortal(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CPortal");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}
void CPortal::Free()
{
	__super::Free();

	if (nullptr != m_pEffect) {
		m_pEffect->Set_Dead();
		SAFE_RELEASE(m_pEffect);
	}
}

void CPortal::Describe_Entity()
{
}
