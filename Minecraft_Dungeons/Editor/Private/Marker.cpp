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
}

void CMarker::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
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
		return E_FAIL;
	}
	m_Desc = *static_cast<MARKER_DESC*>(pArg);

	m_vScale = m_Desc.vScale;
	m_vTranslation = m_Desc.vTranslation;
	XMStoreFloat3(&m_vRadians, XMQuaternionRotationRollPitchYawFromVector(XMLoadFloat4(&m_Desc.vRotationQuaternion)));
	m_iUnitCode = m_Desc.iUnitCode;
	m_iUnitDescribe = m_Desc.iUnitDescribe;

	m_pTransformCom->Set_WorldMatrix( // apply
		XMMatrixTransformation(XMVectorZero(), XMQuaternionIdentity(), XMLoadFloat3(&m_Desc.vScale),
			XMVectorZero(), XMLoadFloat4(&m_Desc.vRotationQuaternion),
			XMLoadFloat3(&m_Desc.vTranslation))
	);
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
	if (FAILED(Add_Component<CModel>(g_iStaticLevel,
		&m_pModelCom,
		m_pGameInstance->Find_Model_Desc(TEXT("Chess_Rook_Statue"))))) {
		return E_FAIL;
	}

	/* Com_Shader */
	if (FAILED(Add_Component<CShader>(g_iStaticLevel,
		&m_pShaderCom,
		m_pGameInstance->Find_Effects(FX_MESH)))) {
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
HRESULT CMarker::SaveAsBinary(HANDLE hFile, DWORD& dwByte)
{
	WriteFile(hFile, &m_iCellIndex, sizeof(_int), &dwByte, nullptr);
	WriteFile(hFile, &m_Desc, sizeof(MARKER_DESC), &dwByte, nullptr);
	return S_OK;
}
HRESULT CMarker::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	if (!ReadFile(hFile, &m_iCellIndex, sizeof(_int), &dwByte, nullptr)) {
		return E_FAIL;
	}
	if (!ReadFile(hFile, &m_Desc, sizeof(MARKER_DESC), &dwByte, nullptr)) {
		return E_FAIL;
	}

	m_vScale = m_Desc.vScale;
	m_vTranslation = m_Desc.vTranslation;
	XMStoreFloat3(&m_vRadians, XMQuaternionRotationRollPitchYawFromVector(XMLoadFloat4(&m_Desc.vRotationQuaternion)));
	m_iUnitCode = m_Desc.iUnitCode;
	m_iUnitDescribe = m_Desc.iUnitDescribe;

	m_pTransformCom->Set_WorldMatrix( // apply
		XMMatrixTransformation(XMVectorZero(), XMQuaternionIdentity(), XMLoadFloat3(&m_Desc.vScale),
			XMVectorZero(), XMLoadFloat4(&m_Desc.vRotationQuaternion),
			XMLoadFloat3(&m_Desc.vTranslation))
	);
	return S_OK;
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
	GUI::DragFloat3("vPosition", reinterpret_cast<_float*>(&m_vTranslation), 1.f, 0.f, 0.f, "%.1f");
	GUI::DragFloat3("m_vRadians", reinterpret_cast<_float*>(&m_vRadians), 1.f, 0.f, 0.f, "%.1f");
	GUI::InputInt("m_iUnitCode", (_int*)&m_iUnitCode);
	GUI::InputInt("m_iUnitDescribe", (_int*)&m_iUnitDescribe);
	if (GUI::Button("Modify")) {
		m_Desc.vScale = m_vScale;
		m_Desc.vTranslation = m_vTranslation;
		m_Desc.iUnitCode = m_iUnitCode;
		m_Desc.iUnitDescribe = m_iUnitDescribe;
		XMStoreFloat4(&m_Desc.vRotationQuaternion, XMQuaternionRotationRollPitchYaw(m_vRadians.x, m_vRadians.y, m_vRadians.z));
		m_pTransformCom->Set_WorldMatrix(
			XMMatrixTransformation(XMVectorZero(), XMQuaternionIdentity(), XMLoadFloat3(&m_Desc.vScale),
			XMVectorZero(), XMLoadFloat4(&m_Desc.vRotationQuaternion),
			XMLoadFloat3(&m_Desc.vTranslation))
		);
	}

	GUI::End();
}
