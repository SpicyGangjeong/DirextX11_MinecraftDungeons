#include "pch.h"
#include "TNT.h"
#include "HitBox.h"
#include "EffectGroup_TNT.h"
#include "GameInstance.h"
#include "InfoInstance.h"
#include "PlayerInfo.h"

CTNT::CTNT(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CTNT::CTNT(const CTNT& rhs)
	: CGameObject(rhs),
	m_pSRV(rhs.m_pSRV)
{
	SAFE_ADDREF(m_pSRV);
}

HRESULT CTNT::Initialize_Prototype()
{
	if FAILED(m_pGameInstance->Load_SRV("../Bin/Resources/Models/TNTBox/T_TNTBox0.dds", &m_pSRV)) {
		return E_FAIL;
	}
	return S_OK;
}

HRESULT CTNT::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))){
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))){
		return E_FAIL;
	}

	return S_OK;
}

void CTNT::Priority_Update(_float fTimeDelta)
{
	m_pTransformCom->RewindMomentum();
}

void CTNT::Update(_float fTimeDelta)
{
	m_vTextureSwapTimer.x += fTimeDelta;
	m_fAccumultatedDuration += fTimeDelta;
	if (m_fMaxDuration <= m_fAccumultatedDuration) {
		Detonate();
		Create_Effect();
	}
	if (true == m_bWhiteTexture) {
		m_vWhiteTextureTimer.x += fTimeDelta;
		if (m_vWhiteTextureTimer.x >= m_vWhiteTextureTimer.y) {
			m_vWhiteTextureTimer.x = 0.f;
			m_bWhiteTexture = false;
		}
	}
	else {
		m_vTextureSwapTimer.x += fTimeDelta;
		if (m_vTextureSwapTimer.x >= m_vTextureSwapTimer.z) {
			m_bWhiteTexture = true;
			m_vTextureSwapTimer.x = 0.f;
			m_vTextureSwapTimer.z *= 0.5f;
			if (m_vTextureSwapTimer.z < m_vTextureSwapTimer.y) {
				m_vTextureSwapTimer.z = m_vTextureSwapTimer.y;
			}
		}
	}

	if (true == m_bThrowned) {
		if (true == m_bMovable) {
			{
				_vector momentum = m_pTransformCom->Get_Speed() * XMLoadFloat3(&m_vDeltaDirection) + XMVectorSet(0.f, -GRAVITY * 0.001f, 0.f, 0.f) * m_fAccumultatedDuration;
				m_pTransformCom->AccumulateMomentum(momentum);
			}
			_vector vCurrentPos = m_pTransformCom->Get_State(STATE::POSITION);
			_vector vCurrentDir = m_pTransformCom->Get_CurrentMomentum();
			_vector vOutDir = {};
			if (SUCCEEDED(m_pNavigationCom->isMove(vCurrentPos, vCurrentDir, vCurrentDir))) {
				if (SUCCEEDED(m_pGameInstance->IsMove(vCurrentPos, vCurrentDir, 0.5f, vCurrentDir))) {
					_vector vDest = XMVectorSetW(vCurrentDir, 0.f) + vCurrentPos;
					m_pTransformCom->Set_State(STATE::POSITION, vDest);
				}
				else {
					m_bMovable = false;
				}
			}
			m_bMovable = !m_pNavigationCom->Compute_Height(m_pTransformCom, fTimeDelta);
		}
	}
	else {
		CTransform* pTransform = m_pOwner->Find_Component<CTransform>("Main_CTransform");
		m_pTransformCom->Set_State(STATE::POSITION, pTransform->Get_State(STATE::POSITION) + XMVectorSet(0.f, 2.f, 0.f, 0.f));
	}
}

void CTNT::Late_Update(_float fTimeDelta)
{

	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
	if (m_bWhiteTexture) {
		m_pGameInstance->Add_RenderGroup(RENDER::BLUR, this, *vPos, m_pTransformCom->Get_Radius());
	}
}

HRESULT CTNT::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}

	_uint		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (_uint i = 0; i < iNumMeshes; i++)
	{
		if (FAILED(m_pModelCom->Bind_BoneMatrices(i, m_pShaderCom, "g_BoneMatrices"))) {
			return E_FAIL;
		}

		if (true == m_bWhiteTexture) {
			if (FAILED(m_pShaderCom->Bind_SRV("g_DiffuseTexture", m_pSRV))) {
				return E_FAIL;
			}
		} else {
			if (FAILED(m_pModelCom->Bind_Material(i, m_pShaderCom, "g_DiffuseTexture", aiTextureType_DIFFUSE, 0))) {
				return E_FAIL;
			}
		}

		if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_MESH::DEFAULT)))) {
			return E_FAIL;
		}

		if (FAILED(m_pModelCom->Render(i))) {
			return E_FAIL;
		}
	}


	return S_OK;
}

HRESULT CTNT::Render_Blur()
{
	return Render();
}

void CTNT::Throw(_float3 vDeltaDirection, _uint iCurrentCell, vector<CCell*>* pCells)
{
	m_bThrowned = true;

	m_vDeltaDirection = vDeltaDirection;
	CNavigation::NAVIGATION_DESC Desc{};
	Desc.iCurrentCellIndex = iCurrentCell;
	Desc.pCells = new vector<CCell*>(*pCells);
	Add_Component<CNavigation>("Main_CNavigation", g_iStaticLevel, &m_pNavigationCom, &Desc);
}

HRESULT CTNT::Ready_Components(void* pArg)
{
	CTransform::TRANSFORM_DESC TransformDesc = {};
	TransformDesc.fRadius = 20.f;
	TransformDesc.fRotationPerSec = XMConvertToRadians(90.f);
	TransformDesc.fSpeedPerSec = 0.35f;

	if (FAILED(__super::Ready_Components(&TransformDesc))) {
		return E_FAIL;
	}
	/* Com_Model */
	if (FAILED(Add_Component<CModel>("Main_CModel", g_iStaticLevel,
		&m_pModelCom,
		m_pGameInstance->Find_Model_Desc(TEXT("Desc_TNTBox"))))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_MESH)))) {
		return E_FAIL;
	}

	return S_OK;
}

HRESULT CTNT::Bind_ShaderResources()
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
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
		return E_FAIL;
	}
	return S_OK;
}

void CTNT::Create_Effect()
{
	CEffectGroup::EFFECTGROUP_DESC Desc = {};
	Desc.vScale = { 1.f, 1.f, 1.f };
	Desc.vEulerRadian = { 0.f, 0.f, 0.f };
	XMStoreFloat3(&Desc.vEulerRadian, m_pTransformCom->Get_RollPitchYawVector());
	XMStoreFloat3(&Desc.vTranslation, m_pTransformCom->Get_State(STATE::POSITION) + XMVectorSet(0.f, 0.01f, 0.f, 0.f));
	Desc.fMaximumLifeTime = Desc.fAnimDuration = 1.f;
	Desc.fPlaySpeed = 1.f;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CEffectGroup_TNT>(g_iStaticLevel, CURRENT_LEVEL, LAYER_EFFECT, &Desc))) {
		assert(false);
	}
}
void CTNT::Detonate()
{
	_uint iSound = SOUND::SD_KIND::EXPLODE_MULTI00 + m_pGameInstance->Random_Int(0, 4);
	m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, false);
	m_bDead = true;
	_float fPower = 700.f;
	{
		CHitBox::HITBOX_DESC HitBoxDesc = {};
		HitBoxDesc.pInfo.iColliderGroup = ENUM_CLASS(COLLIDABLEOBJECT::NEUTRAL_HITBOX);
		HitBoxDesc.pInfo.pCaster = m_pOwner;
		HitBoxDesc.pInfo.fDamage = fPower;
		HitBoxDesc.pInfo.fDuration = 2.f;
		HitBoxDesc.pInfo.fSpeed = 0.f;
		HitBoxDesc.pInfo.vDeltaScale = { 1.0f, 1.0f, 1.0f };
		HitBoxDesc.pInfo.u64DamageType = { CHitBox::DAMAGE_TYPE::NORMAL };
		XMStoreFloat3(&HitBoxDesc.pInfo.vDeltaDirection, XMVector3Normalize(XMVectorSetY(m_pTransformCom->Get_State(STATE::LOOK), 0.f)));
		XMStoreFloat4x4(&HitBoxDesc.pInfo.worldMatrix, m_pTransformCom->Get_XMWorldMatrix());
		CBounding_Sphere::BOUNDING_SPHERE_DESC* pSphereDesc = new CBounding_Sphere::BOUNDING_SPHERE_DESC();
		pSphereDesc->eType = COLLIDER::SPHERE;
		pSphereDesc->fRadius = 7.f;
		pSphereDesc->vCenter = { 0.f, 0.f, 0.f };
		HitBoxDesc.pBoundingDesc = pSphereDesc;

		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, &HitBoxDesc, m_pOwner, nullptr))) {
			assert(false);
		}
		Safe_Delete(pSphereDesc);
		HitBoxDesc.pBoundingDesc = nullptr;
	}
}

CTNT* CTNT::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CTNT* pInstance = new CTNT(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CTNT");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CTNT::Clone(void* pArg, CGameObject* pOwner)
{
	CTNT* pInstance = new CTNT(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CTNT");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CTNT::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pNavigationCom);
	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
	SAFE_RELEASE(m_pSRV);
}

void CTNT::Describe_Entity()
{
}
