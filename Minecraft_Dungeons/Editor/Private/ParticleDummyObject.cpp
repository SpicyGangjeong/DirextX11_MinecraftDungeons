#include "pch.h"
#include "ParticleDummyObject.h"
#include "GameInstance.h"

CParticleDummyObject::CParticleDummyObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CGameObject(pDevice, pContext)
{

}
CParticleDummyObject::CParticleDummyObject(const CParticleDummyObject& rhs)
	:CGameObject(rhs)
{

}

void CParticleDummyObject::Priority_Update(_float fTimeDelta)
{

}
void CParticleDummyObject::Update(_float fTimeDelta)
{

}
void CParticleDummyObject::Late_Update(_float fTimeDelta)
{
	_float4* vPos = (_float4*)(m_pTransformCom->Get_WorldMatrixPtr()->m[3]);
	Compute_Depth();
	m_pGameInstance->Add_RenderGroup(RENDER::BLEND, this, *vPos, m_pTransformCom->Get_Radius());
}
HRESULT CParticleDummyObject::Render()
{
	if (FAILED(Bind_ShaderResources())) {
		return E_FAIL;
	}
	//if (FAILED(m_pShaderCom->Begin(m_Desc.iCurrentShaderPass))) {
	//	return E_FAIL;
	//}
	return S_OK;
}

HRESULT CParticleDummyObject::SaveAsBinary(HANDLE hFile, DWORD& dwByte)
{
	return S_OK;
}
HRESULT CParticleDummyObject::LoadAsBinary(HANDLE hFile, DWORD& dwByte)
{
	return S_OK;
}
HRESULT CParticleDummyObject::Initialize_Prototype()
{
	return S_OK;
}
HRESULT CParticleDummyObject::Initialize(void* pArg)
{
	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	if (FAILED(Ready_Components(pArg))) {
		return E_FAIL;
	}

	return S_OK;
}
HRESULT CParticleDummyObject::Bind_ShaderResources()
{
	return S_OK;
}
HRESULT CParticleDummyObject::Ready_Components(void* pArg)
{
	{
		CTransform::TRANSFORM_DESC Desc{};
		Desc.fRadius = 5.f;
		Desc.fRotationPerSec = XMConvertToRadians(60.f);
		Desc.fSpeedPerSec = 10.f;
		if (FAILED(__super::Ready_Components(pArg))) {
			return E_FAIL;
		}
	}
	{
		/* Com_Shader */
		if (FAILED(Add_Component<CShader>("Main_CShader", g_iStaticLevel, &m_pShaderCom,
			m_pGameInstance->Find_Shader_Effects(FX_MESH)))) {
			return E_FAIL;
		}
	}
	return S_OK;
}

CParticleDummyObject* CParticleDummyObject::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CParticleDummyObject* pInstance = new CParticleDummyObject(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Created : CParticleDummyObject");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CParticleDummyObject* CParticleDummyObject::Clone(void* pArg, CGameObject* pOwner)
{
	CParticleDummyObject* pInstance = new CParticleDummyObject(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CParticleDummyObject");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CParticleDummyObject::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pShaderCom);
}

void CParticleDummyObject::Describe_Entity()
{
	GUI::PushItemWidth(150.f);
	{

	}
	GUI::PopItemWidth();
}
