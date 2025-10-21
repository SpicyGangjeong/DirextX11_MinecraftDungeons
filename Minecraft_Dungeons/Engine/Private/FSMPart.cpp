#include "pch.h"

#include "FSMPart.h"
#include "State.h"


CFSMPart::CFSMPart(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	:CPartObject(pDevice, pContext)
{
}

CFSMPart::CFSMPart(const CFSMPart& rhs)
	:CPartObject(rhs)
{
}

void CFSMPart::ChangeState(size_t iHashState)
{
	if (nullptr != m_pCurrentState){
		if (IsEnable(iHashState)){
			return;
		}
		m_pCurrentState->Exit();
		m_pCurrentState->Await();
		SAFE_RELEASE(m_pCurrentState);
	}
	m_pCurrentState = m_pStates->at(iHashState);
	SAFE_ADDREF(m_pCurrentState);
	m_pCurrentState->Enter();
}
void CFSMPart::Priority_Update(_float fTimeDelta)
{
}
void CFSMPart::Update(_float fDeltaTime)
{
	GUI::Text("%llu", *m_pStateMask);
	if (nullptr != m_pCurrentState)
	{
		m_pCurrentState->Update(fDeltaTime);
	}
}

void CFSMPart::Late_Update(_float fTimeDelta)
{
}

HRESULT CFSMPart::Render()
{
	return S_OK;
}

HRESULT CFSMPart::Initialize_Prototype()
{
	return S_OK;
}

HRESULT CFSMPart::Initialize(void* pArg)
{

	if (FAILED(__super::Initialize(pArg))) {
		return E_FAIL;
	}
	FSM_DESC* pDesc = static_cast<FSM_DESC*> (pArg);
	m_pStates = pDesc->pStates; // &(nullptr)에 대한 포인터임, CFSM의 이니셜라이즈가 불린 이후에 스테이츠가 해당 주소로 들어옴
	m_pStateMask = pDesc->stateMask;
	m_pParentTransformCom = pDesc->pParentTransform;

	return S_OK;
}

HRESULT CFSMPart::Bind_ShaderResources()
{
	return S_OK;
}

CFSMPart* CFSMPart::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CFSMPart* pInstance = new CFSMPart(pDevice, pContext);

	if (FAILED(pInstance->Initialize_Prototype()))
	{
		MSG_BOX("Failed to Create : CFSMPart");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

CFSMPart* CFSMPart::Clone(void* pArg, CGameObject* pOwner)
{
	CFSMPart* pInstance = new CFSMPart(*this);
	pInstance->m_pOwner = pOwner;
	if (FAILED(pInstance->Initialize(pArg)))
	{
		MSG_BOX("Failed to Cloned : CFSMPart");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CFSMPart::Free()
{
	__super::Free();

	SAFE_RELEASE(m_pCurrentState);
	
	if (nullptr != m_pStates) {
		unordered_map<size_t, class CState*>::iterator iter = m_pStates->begin();
		for (; iter != m_pStates->end(); ++iter) {
			SAFE_RELEASE(iter->second);
		}
	}
}

void CFSMPart::Describe_Entity()
{
}
