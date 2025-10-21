#pragma once

#include "Base.h"
#include "PartObject.h"

NS_BEGIN(Engine)

class ENGINE_DLL CFSMPart final : public CPartObject
{
public:
	typedef struct tagFSMDesc : public PARTOBJECT_DESC
	{
		unordered_map<size_t, class CState*>* pStates = { nullptr };
		size_t* stateMask = { nullptr };
	}FSM_DESC;
private:
	CFSMPart(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CFSMPart(const CFSMPart& rhs);
	virtual ~CFSMPart() = default;

public:
	void ChangeState(size_t iHashState);
	void Priority_Update(_float fTimeDelta) override;
	void Update(_float fTimeDelta) override;
	void Late_Update(_float fTimeDelta) override;
	HRESULT Render() override;
	inline void		Enable_State(size_t stateMask) { *m_pStateMask |= stateMask; }
	inline void		Disable_State(size_t stateMask) { *m_pStateMask &= ~stateMask; }
	inline _bool	IsEnable(size_t stateMask) const { return (*m_pStateMask & stateMask) != 0; }
	inline void		Set_State(size_t initialStateMask) { *m_pStateMask = initialStateMask; }

private:
	virtual HRESULT Initialize_Prototype();
	virtual HRESULT Initialize(void* pArg);
	HRESULT Bind_ShaderResources() override;

private:
	size_t*						m_pStateMask = { 0 };
	class CState*				m_pCurrentState = nullptr;
	unordered_map<size_t, class CState*>* m_pStates = {};
public:
	static CFSMPart* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CFSMPart* Clone(void* pArg, CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END
