#pragma once

#include "Client_Define.h"
#include "Hostile.h"

NS_BEGIN(Engine)
class CFSMPart;
class CState;
NS_END

NS_BEGIN(Client)

class CRedStoneMonstrosity final : public CHostile
{
private:
	CRedStoneMonstrosity(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CRedStoneMonstrosity(const CRedStoneMonstrosity& rhs);
	virtual ~CRedStoneMonstrosity() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	class CFSMPart*								m_pFSMPart = { nullptr };
	class CBody_RedStoneMonstrosity*		m_pBodyPart = { nullptr };
	unordered_map<size_t, class CState*>	m_pStates = {};

private:
	HRESULT Bind_ShaderResources() override;
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_PartObjects();
	void Ready_States();
	virtual void Dead()override;
	virtual void Dammage()override;

public:
	static CRedStoneMonstrosity* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END