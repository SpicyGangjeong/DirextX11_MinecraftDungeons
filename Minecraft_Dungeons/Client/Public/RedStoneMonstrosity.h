#pragma once

#include "Client_Define.h"
#include "ContainerObject.h"

NS_BEGIN(Engine)
class CFSM;
class CState;
NS_END

NS_BEGIN(Client)

class CRedStoneMonstrosity final : public CContainerObject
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
	virtual void Set_Target(CGameObject* pTarget);

private:
	size_t									m_iStateMask = {  };
	class CFSM*								m_pFSMPart = { nullptr };
	class CBody_RedStoneMonstrosity*		m_pBodyPart = { nullptr };
	unordered_map<size_t, class CState*>	m_pStates = {};
	CGameObject*							m_pTarget = {};
	_float									m_fTargetDistance = { 100.f };

private:
	HRESULT Bind_ShaderResources() override;
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_PartObjects();
	void Ready_States();
	_vector Get_TargetDistance();

public:
	static CRedStoneMonstrosity* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END