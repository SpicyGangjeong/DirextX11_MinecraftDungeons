#include "pch.h"
#include "BuffInfo.h"
#include "Hostile.h"
#include "Player.h"
#include "InfoInstance.h"
#include "PlayerInfo.h"

CBuffInfo::CBuffInfo(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: m_pDevice(pDevice),
	m_pContext(pContext),
	m_pInfoInstance(CInfoInstance::GetInstance())
{
	SAFE_ADDREF(m_pDevice);
	SAFE_ADDREF(m_pContext);
	SAFE_ADDREF(m_pInfoInstance);
}

void CBuffInfo::Change_Level()
{
	for (list<BUFFDESC>::iterator iter = m_Buffs.begin(); iter != m_Buffs.end();) {
		if ((*iter).pObject->GetCollisionID() != ENUM_CLASS(COLLIDABLEOBJECT::PLAYER)) {
			SAFE_RELEASE((*iter).pObject);
			iter = m_Buffs.erase(iter);
		}
		else {
			iter++;
		}
	}
}

HRESULT CBuffInfo::Update(_float fTimeDelta)
{
	for (list<BUFFDESC>::iterator iter = m_Buffs.begin(); iter != m_Buffs.end();){
		CGameObject* pObject = (*iter).pObject;
		if (true == pObject->isDead()) {
			SAFE_RELEASE(pObject);
			iter = m_Buffs.erase(iter);
			continue;
		}


		_uint iCollideNumber = pObject->GetCollisionID();
		switch (iCollideNumber)
		{
		case ENUM_CLASS(COLLIDABLEOBJECT::PLAYER):
		{
			CPlayer* pPlayer = static_cast<CPlayer*>(pObject);
			CInfoInstance::GetInstance()->Modify_Stat(ENUM_CLASS(CPlayerInfo::STAT::HP), (_float)(*iter).iDamage);

			(*iter).fDuration -= fTimeDelta;
			if ((*iter).fDuration <= 0.f) {
				SAFE_RELEASE(pObject);
				iter = m_Buffs.erase(iter);
				continue;
			}
		}
			break;
		default:
		{
			CHostile* pMonster = static_cast<CHostile*>(pObject);
			pMonster->Get_Dammage((_float)(*iter).iDamage, false);

			(*iter).fDuration -= fTimeDelta;
			if ((*iter).fDuration <= 0.f) {
				SAFE_RELEASE(pObject);
				iter = m_Buffs.erase(iter);
				continue;
			}
		}
			break;
		}


		++iter;
	}
	return S_OK;
}

void CBuffInfo::Push_Buff(CGameObject* pObject, _int iDamage, _float fDuration)
{
	m_Buffs.push_back({ pObject, iDamage, fDuration });
	SAFE_ADDREF(pObject);
}

HRESULT CBuffInfo::Initialize()
{
	return S_OK;
}
CBuffInfo* CBuffInfo::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
	CBuffInfo* pInstance = new CBuffInfo(pDevice, pContext);
	if (FAILED(pInstance->Initialize())) {
		SAFE_RELEASE(pInstance);
	}
	return pInstance;
}
void CBuffInfo::Free()
{
	__super::Free();

	for (BUFFDESC& pBuff : m_Buffs) {
			SAFE_RELEASE(pBuff.pObject);
	} m_Buffs.clear();

	SAFE_RELEASE(m_pInfoInstance);
	SAFE_RELEASE(m_pContext);
	SAFE_RELEASE(m_pDevice);
}