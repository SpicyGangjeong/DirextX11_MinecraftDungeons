#include "pch.h"
#include "Arrow.h"


CArrow::CArrow(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: CGameObject{ pDevice, pContext }
{
}

CArrow::CArrow(const CArrow& rhs)
	: CGameObject(rhs)
{
}

HRESULT CArrow::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CArrow::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}

	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}

void CArrow::Priority_Update(_float fTimeDelta)
{

}

void CArrow::Update(_float fTimeDelta)
{
	if (true == m_pHitBox->isDead()) { 
		m_bDead = true; 
	}

	m_pTransformCom->Set_State(STATE::POSITION, m_pTransformCom->Get_State(STATE::POSITION) + XMLoadFloat3(&m_vDeltaDir) * m_pTransformCom->Get_Speed());
	m_pTransformCom->Turn(m_pTransformCom->Get_State(STATE::LOOK), fTimeDelta);
}

void CArrow::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CArrow::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}

	if (FAILED(m_pModelCom->Bind_BoneMatrices(0, m_pShaderCom, "g_BoneMatrices"))) {
		return E_FAIL;
	}

	if (FAILED(m_pModelCom->Bind_Material(0, m_pShaderCom, "g_DiffuseTexture", aiTextureType_DIFFUSE, 0))) {
		return E_FAIL;
	}

	if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_MESH::DEFAULT)))) {
		return E_FAIL;
	}

	if (FAILED(m_pModelCom->Render(0))) {
		return E_FAIL;
	}


	return S_OK;
}

void CArrow::OnCollision(CGameObject* pOther)
{
}

void CArrow::OnHit(CGameObject* pOther, CGameObject* pCaller)
{
	if (pOther->GetCollisionID() == ENUM_CLASS(COLLIDABLEOBJECT::PLAYER)) {
		m_bDead = true;
		_uint iSound = SOUND::SD_KIND::BOW_HITLOVIKA00 + m_pGameInstance->Random_Int(0, 4);
		m_pGameInstance->Sound_Play((SOUND::SD_KIND)iSound, SD_CHANNEL_GROUP::VOICE, false, false);

	}
}

HRESULT CArrow::Ready_Components(void* pArg)
{
	// (중력 적용 안받음.나중에 추가할거 다 추가하고나서 중력 할지 말지 결정할 것)
	// ( 계획상 지금은 투사체가 화살밖에 없어서 굳이 추상화 해서 건들 필요 x )

	CArrow::ARROW_DESC* pDesc = static_cast<CArrow::ARROW_DESC*>(pArg);
	pDesc->pInfo.pCaster = this;
	m_vDeltaDir = pDesc->pInfo.vDeltaDirection;

	CTransform::TRANSFORM_DESC DescTransfrom = {};
	DescTransfrom.fRadius = 30.f;
	DescTransfrom.fRotationPerSec = XMConvertToRadians(2880.f);
	DescTransfrom.fSpeedPerSec = pDesc->pInfo.fSpeed;
	if (FAILED(__super::Ready_Components(&DescTransfrom))) {
		return E_FAIL;
	}
	_vector vPivot = XMLoadFloat3(&pDesc->pBoundingDesc->vCenter);
	m_pTransformCom->Set_WorldMatrix(pDesc->pInfo.worldMatrix);
	m_pTransformCom->LookAt(m_pTransformCom->Get_State(STATE::POSITION) + XMLoadFloat3(&m_vDeltaDir));
	m_pTransformCom->Set_State(STATE::POSITION, m_pTransformCom->Get_State(STATE::POSITION)
		+ XMVectorSelect(vPivot, XMVectorZero(), XMVectorSelectControl(1, 0, 1, 1))
		+ XMVectorGetZ(vPivot) * m_pTransformCom->Get_State(STATE::LOOK)
	);


	/* Com_Model */
	if (FAILED(Add_Component<CModel>("Main_CModel", g_iStaticLevel,
		&m_pModelCom,
		m_pGameInstance->Find_Model_Desc(TEXT("Desc_Arrow"))))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Shader_Effects(FX_MESH)))) {
		return E_FAIL;
	}
	{ // HitBox
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CHitBox>(g_iStaticLevel, CURRENT_LEVEL, LAYER_HITBOX, pArg, this, (CGameObject**)(&m_pHitBox)))) {
			assert(false);
		}
	}
	return S_OK;
}

HRESULT CArrow::Bind_ShaderResources()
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
	;

	return S_OK;
}

CArrow* CArrow::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CArrow* pInstance = new CArrow(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CArrow");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CGameObject* CArrow::Clone(void* pArg, CGameObject* pOwner)
{
	CArrow* pInstance = new CArrow(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CArrow");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CArrow::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CArrow::Describe_Entity()
{
}
