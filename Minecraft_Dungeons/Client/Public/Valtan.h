#pragma once

#include "Client_Define.h"
#include "Hostile.h"

NS_BEGIN(Engine)
class CFSM;
class CState;
NS_END

NS_BEGIN(Client)

class CValtan final : public CHostile
{
private:
	CValtan(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CValtan(const CValtan& rhs);
	virtual ~CValtan() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	class CFSM* m_pFSMPart = { nullptr };
	class CBody_Valtan* m_pBodyPart = { nullptr };
	unordered_map<size_t, class CState*>	m_pStates = {};

private:
	HRESULT Bind_ShaderResources() override;
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_PartObjects();
	void Ready_States();

public:
	static CValtan* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END