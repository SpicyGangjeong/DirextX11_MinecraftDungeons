#pragma once

#include "Base.h"

NS_BEGIN(Engine)

class CCollider_Manager final : public CBase
{
private:
	CCollider_Manager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CCollider_Manager() = default;

public:
	void	Refresh_Collider_Manager();
	void	Render();
	HRESULT Add_ColliderGroup(_uint iRenderGroup, class CBounding* pBounding);

private:
	ID3D11Device*						m_pDevice = { nullptr };
	ID3D11DeviceContext*				m_pContext = { nullptr };
	list<class CBounding*>*				m_ColliderObject = { nullptr };
	class CGameInstance*				m_pGameInstance = { nullptr };

	_uint	m_iMaxColliderGroup = {};

private:
	HRESULT Initialize(_uint iMaxColliderGroup);

public:
	static CCollider_Manager* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void Free();
};

NS_END