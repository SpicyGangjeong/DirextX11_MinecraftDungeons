#include "pch.h"
#include "MonsterInfo.h"
#include "GameObject.h"
#include "InfoInstance.h"

CMonsterInfo::CMonsterInfo(ID3D11Device* pDevice, ID3D11DeviceContext* pContext) 
	: m_pDevice(pDevice),
	m_pContext(pContext),
	m_pInfoInstance (CInfoInstance::GetInstance())
{
	SAFE_ADDREF(m_pDevice);
	SAFE_ADDREF(m_pContext);
	SAFE_ADDREF(m_pInfoInstance);
}

void CMonsterInfo::Change_Level()
{
	for (CGameObject* pObject : m_pPlayerForces) {
		SAFE_RELEASE(pObject);
	} m_pPlayerForces.clear();
}

void CMonsterInfo::Push_PlayerForce(CGameObject* pObject)
{
	m_pPlayerForces.push_back(pObject);
	SAFE_ADDREF(pObject);
}

pair<CGameObject*, _float> CMonsterInfo::Get_NearestPlayerForce(_fvector vPosition)
{
	_float fLength = FLT_MAX;
	CGameObject* pNearest = { nullptr };

	for (vector<CGameObject*>::iterator iter = m_pPlayerForces.begin(); iter != m_pPlayerForces.end();++iter) {

		CTransform* pTransform = (*iter)->Find_Component<CTransform>("Main_CTransform");
		_float fNewLength = XMVectorGetX(XMVector3LengthSq(pTransform->Get_State(STATE::POSITION) - vPosition));

		if (nullptr == pNearest) {
			pNearest = (*iter);
			fLength = fNewLength;
			continue;
		}
		if (fNewLength < fLength) {
			pNearest = (*iter);
			fLength = fNewLength;
		}
	}
	return { pNearest, fLength };
}

HRESULT CMonsterInfo::Update(_float fTimeDelta)
{
	for (vector<CGameObject*>::iterator iter = m_pPlayerForces.begin() ; iter != m_pPlayerForces.end();) {
		if (true == (*iter)->isDead()) {
			SAFE_RELEASE(*iter);
			iter = m_pPlayerForces.erase(iter);
		}
		else {
			iter++;
		}
	}
	return S_OK;
}

HRESULT CMonsterInfo::Initialize()
{
	return S_OK;
}
CMonsterInfo* CMonsterInfo::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CMonsterInfo* pInstance = new CMonsterInfo(pDevice, pContext);
	if (FAILED(pInstance->Initialize())) {
		SAFE_RELEASE(pInstance);
	}
	return pInstance;
}
void CMonsterInfo::Free()
{
	__super::Free();

	for (CGameObject* pObject : m_pPlayerForces) {
		SAFE_RELEASE(pObject);
	}m_pPlayerForces.clear();

	SAFE_RELEASE(m_pInfoInstance);
	SAFE_RELEASE(m_pContext);
	SAFE_RELEASE(m_pDevice);
}