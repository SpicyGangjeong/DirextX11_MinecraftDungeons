#include "pch.h"
#include "Marker.h"

CMarker::CMarker(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CGameObject(pDevice, pContext)
{
}

CMarker::CMarker(const CMarker& rhs)
	:CGameObject(rhs)
{
	memset(m_szActiveEventName, 0, sizeof(_char) * _MAX_PATH);
}

void CMarker::Priority_Update(_float fTimeDelta)
{
}

void CMarker::Update(_float fTimeDelta)
{
}

void CMarker::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	m_pGameInstance->Add_RenderGroup(RENDER::BLUR, this, *vPos, m_pTransformCom->Get_Radius());
	m_pGameInstance->Add_RenderGroup(RENDER::NONBLEND, this, *vPos, m_pTransformCom->Get_Radius());
}

HRESULT CMarker::Render()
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

		if (FAILED(m_pModelCom->Bind_Material(i, m_pShaderCom, "g_DiffuseTexture", aiTextureType_DIFFUSE, 0))) {
			return E_FAIL;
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

HRESULT CMarker::Render_Blur()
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

		if (FAILED(m_pModelCom->Bind_Material(i, m_pShaderCom, "g_DiffuseTexture", aiTextureType_DIFFUSE, 0))) {
			return E_FAIL;
		}

		if (FAILED(m_pShaderCom->Begin(ENUM_CLASS(SHADER_PASS_MESH::BLUR)))) {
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

	ApplyChange_NotIndex();
	return S_OK;
}

void CMarker::ApplyChange_NotIndex()
{
	m_vScale = m_Desc.vScale;
	m_vTranslation = m_Desc.vTranslation;
	m_vDegrees = m_Desc.vRotationDegree;
	m_iUnitCode = m_Desc.iUnitCode;
	m_iUnitDescribe = m_Desc.iUnitDescribe;
	strcpy_s(m_szActiveEventName, m_Desc.szActiveEventName);
	m_pTransformCom->Set_WorldMatrix( // apply
		XMMatrixScaling(m_Desc.vScale.x, m_Desc.vScale.y, m_Desc.vScale.z) *
		XMMatrixRotationRollPitchYaw(XMConvertToRadians(m_Desc.vRotationDegree.x), XMConvertToRadians(m_Desc.vRotationDegree.y), XMConvertToRadians(m_Desc.vRotationDegree.z)) *
		XMMatrixTranslation(m_Desc.vTranslation.x, m_Desc.vTranslation.y, m_Desc.vTranslation.z)
	);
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
	if (FAILED(m_pShaderCom->Bind_RawValue("g_fFar", m_pGameInstance->Get_CurrentCameraFar(), sizeof(_float)))) {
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
	if (FAILED(Add_Component<CModel>("Main_CModel", g_iStaticLevel,
		&m_pModelCom,
		m_pGameInstance->Find_Model_Desc(TEXT("Desc_Chess_Rook_Statue"))))) {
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

const MARKER_DESC* CMarker::Get_MarkerDesc()
{
	return &m_Desc;
}
void CMarker::SubtractIndex()
{
	m_Desc.iCellIndex--;
}
HRESULT CMarker::SaveAsBinary(HANDLE hFile, DWORD& dwByte)
{
	WriteFile(hFile, &m_Desc, sizeof(MARKER_DESC), &dwByte, nullptr);

	return S_OK;
}
HRESULT CMarker::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	if (!ReadFile(hFile, &m_Desc, sizeof(MARKER_DESC), &dwByte, nullptr)) {
		return E_FAIL;
	}
	ApplyChange_NotIndex();
	return S_OK;
}
void CMarker::Set_Dead()
{
	m_bDead = true;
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
	GUI::InputText("ActiveEvent", m_szActiveEventName, _MAX_PATH);
	GUI::DragFloat3("vPosition", reinterpret_cast<_float*>(&m_vTranslation), 0.1f, 0.f, 0.f, "%.1f");
	GUI::DragFloat3("m_vRadians", reinterpret_cast<_float*>(&m_vDegrees), 1.f, 0.f, 0.f, "%.1f");
	GUI::InputInt("m_iUnitCode", &m_iUnitCode);
	GUI::InputInt("m_iUnitDescribe", &m_iUnitDescribe);
	if (GUI::Button("Modify")) {
		strcpy_s(m_Desc.szActiveEventName, m_szActiveEventName);
		m_Desc.vScale = m_vScale;
		m_Desc.vTranslation = m_vTranslation;
		m_Desc.iUnitCode = m_iUnitCode;
		m_Desc.iUnitDescribe = m_iUnitDescribe;
		m_Desc.vRotationDegree = m_vDegrees;
		m_pTransformCom->Set_WorldMatrix( // apply
			XMMatrixScaling(m_Desc.vScale.x, m_Desc.vScale.y, m_Desc.vScale.z) *
			XMMatrixRotationRollPitchYaw(XMConvertToRadians(m_Desc.vRotationDegree.x), XMConvertToRadians(m_Desc.vRotationDegree.y), XMConvertToRadians(m_Desc.vRotationDegree.z)) *
			XMMatrixTranslation(m_Desc.vTranslation.x, m_Desc.vTranslation.y, m_Desc.vTranslation.z)
		);
	}
}
