#pragma once
#include "Base.h"
#include "Client_Define.h"
NS_BEGIN(Engine)
class CGameObject;
NS_END

NS_BEGIN(Client)

class CBuffInfo : public CBase
{
private:
	typedef struct tagBUFFDesc {
		CGameObject*	pObject = { nullptr };
		_int			iDamage = { };
		_float			fDuration = { };
	}BUFFDESC;
private:
	NO_COPY(CBuffInfo)
		CBuffInfo(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CBuffInfo() = default;

public:
	void	Change_Level();
	HRESULT Update(_float fTimeDelta);
	void	Push_Buff(CGameObject* pObject, _int iDamage, _float fDuration);

private:
	ID3D11Device* m_pDevice = { nullptr };
	ID3D11DeviceContext* m_pContext = { nullptr };
	class CInfoInstance* m_pInfoInstance = { nullptr };

	list<BUFFDESC> m_Buffs = { };

private:
	HRESULT Initialize();

public:
	static CBuffInfo* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void Free() override;
};

NS_END