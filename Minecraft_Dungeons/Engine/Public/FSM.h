#pragma once

#include "Base.h"
#include "PartObject.h"

NS_BEGIN(Engine)

NS_BEGIN(FSM)

class ENGINE_DLL CFSM final : public CPartObject
{
public:
	typedef struct tagFSMDesc : public PARTOBJECT_DESC
	{
		map<size_t, class CState*>* pStates = { nullptr };
	}FSM_DESC;
private:
	CFSM(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CFSM(const CFSM& rhs);
	virtual ~CFSM() = default;

public:
	void ChangeState(size_t iHashState);
	void Priority_Update(_float fTimeDelta) override;
	void Update(_float fTimeDelta) override;
	void Late_Update(_float fTimeDelta) override;
	HRESULT Render() override;

private:
	virtual HRESULT Initialize_Prototype();
	virtual HRESULT Initialize(void* pArg);
	HRESULT Bind_ShaderResources() override;

private:
	class CState* m_pCurrentState = nullptr;
	map<size_t, class CState*>* m_pStates = { nullptr };
public:
	static CFSM* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CFSM* Clone(void* pArg, CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END

NS_END