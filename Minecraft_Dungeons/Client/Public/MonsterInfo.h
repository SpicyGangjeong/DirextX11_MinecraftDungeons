#pragma once
#include "Base.h"
#include "Client_Define.h"
NS_BEGIN(Engine)
class CGameObject;
NS_END

NS_BEGIN(Client)

class CMonsterInfo : public CBase
{
private:
	NO_COPY(CMonsterInfo)
	CMonsterInfo(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CMonsterInfo() = default;

public:
	void	Change_Level();
	void	Push_PlayerForce(CGameObject* pObject);
	pair<CGameObject*, _float> Get_NearestPlayerForce(_fvector vPosition);
	HRESULT Update(_float fTimeDelta);

	// void Push_EventMonster();

private:
	ID3D11Device*			m_pDevice = { nullptr };
	ID3D11DeviceContext*	m_pContext = { nullptr };
	class CInfoInstance*	m_pInfoInstance = { nullptr };
	vector<CGameObject*>	m_pPlayerForces = {};
	_int					m_iCurrentActiveMonster = { 0 };

private:
	HRESULT Initialize();

public:
	static CMonsterInfo* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void Free() override;
};

NS_END