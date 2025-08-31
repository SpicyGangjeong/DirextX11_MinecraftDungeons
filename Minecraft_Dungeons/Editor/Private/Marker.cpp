#include "pch.h"
#include "Marker.h"

CMarker::CMarker(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CGameObject(pDevice, pContext)
{
}

CMarker::CMarker(const CMarker& rhs)
	:CGameObject(rhs)
{
}

void CMarker::Priority_Update(_float fTimeDelta)
{
}

void CMarker::Update(_float fTimeDelta)
{
	m_pModelCom->Play_Animation(fTimeDelta);
}

void CMarker::Late_Update(_float fTimeDelta)
{

	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this);
}

HRESULT CMarker::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}


	_uint		iNumMeshes = m_pModelCom->Get_NumMeshes();

	for (_uint i = 0; i < iNumMeshes; i++)
	{
		if (m_pModelCom->Get_Type() == MODEL::ANIM) {
			if (FAILED(m_pModelCom->Bind_BoneMatrices(i, m_pShaderCom, "g_BoneMatrices"))) {
				return E_FAIL;
			}
		}

		if (FAILED(m_pModelCom->Bind_Material(i, m_pShaderCom, "g_DiffuseTexture", aiTextureType_DIFFUSE, 0))) {
			return E_FAIL;
		}

		if (FAILED(m_pShaderCom->Begin(0))) {
			return E_FAIL;
		}

		if (FAILED(m_pModelCom->Render(i))) {
			return E_FAIL;
		}
	}



	return S_OK;
}

HRESULT CMarker::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CMarker::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}
	if (nullptr == pArg) {
		return S_OK;
	}
	m_Desc = *static_cast<MARKER_DESC*>(pArg);
	if (nullptr != m_Desc.pArgs) {
		assert(false);
	}
	m_pTransformCom->Set_State(STATE::POSITION, XMVectorSetW(XMLoadFloat3(&m_Desc.vPosition), 1.f));
	_bool		bSizable = { false };
	_bool		bTriggerable = { false };
	_bool		bHostile = { false };
	_bool		bMovable = { true };
	_float3		vPosition = { };
	_int		vInitial_SPIN[3] = { 0, 0, 0 };
	_int		iUnitCode = { 0 };
	_int		iUnitDescribe = { 0 };
	_uint		iAdditionalInfoByteSize = { 0 };
	void* pArgs = { nullptr };

	return S_OK;
}

HRESULT CMarker::Bind_ShaderResources()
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
	return S_OK;
}

HRESULT CMarker::Ready_Components(void* pArg) 
{
	if (FAILED(__super::Ready_Components(pArg))) {
		return E_FAIL;
	}

	/* Com_Model */
	if (FAILED(Add_Component<CModel>(ENUM_CLASS(LEVEL::STATIC),
		&m_pModelCom,
		m_pGameInstance->Find_Model_Desc(TEXT("Desc_VIAPET"))))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>(ENUM_CLASS(LEVEL::STATIC),
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(FX_ANIMMESH)))) {
		return E_FAIL;
	}
	return S_OK;
}

CMarker* CMarker::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CMarker* pInstance = new CMarker(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CMarker");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CMarker* CMarker::CopyTemplateMarker(_float3& vPosition)
{
	CMarker* pMarker = { nullptr };
	m_Desc.vPosition = vPosition;
	if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CMarker>(ENUM_CLASS(LEVEL::STATIC), CURRENT_LEVEL, LAYER_CUBE, &m_Desc, nullptr, (CGameObject**)pMarker))) {
		return pMarker;
	}
	return pMarker;
}

CMarker* CMarker::Clone(void* pArg, CGameObject* pOwner)
{
	CMarker* pInstance = new CMarker(*this);

	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CMarker");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CMarker::Free()
{
	__super::Free();


	SAFE_RELEASE(m_pModelCom);
	SAFE_RELEASE(m_pShaderCom);
}

void CMarker::Describe_Entity()
{
	GUI::Begin("MarkerDesc");
	GUI::Checkbox("bSizable", &m_Desc.bSizable);
	GUI::Checkbox("bTriggerable", &m_Desc.bTriggerable);
	GUI::Checkbox("bHostile", &m_Desc.bHostile);
	GUI::Checkbox("bMovable", &m_Desc.bMovable);
	GUI::DragFloat3("vPosition", reinterpret_cast<_float*>(&m_Desc.vPosition), 1.f, 0.f, 0.f, "%.3f", ImGuiSliderFlags_NoInput);
	GUI::DragInt3("vInitial_Spin", reinterpret_cast<_int*>(&m_Desc.vInitial_SPIN), 1, -180, 180);
	GUI::InputInt("iUnitCode", &m_Desc.iUnitCode);
	GUI::InputInt("iUnitDescribe", &m_Desc.iUnitDescribe);
	m_pTransformCom->Rotation(XMConvertToRadians((_float)m_Desc.vInitial_SPIN[0]), XMConvertToRadians((_float)m_Desc.vInitial_SPIN[1]), XMConvertToRadians((_float)m_Desc.vInitial_SPIN[2]));

	GUI::End();
}
