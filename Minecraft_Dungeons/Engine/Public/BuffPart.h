#pragma once

#include "PartObject.h"

NS_BEGIN(Engine)

class ENGINE_DLL CBuffPart final : public CPartObject
{
private:
	struct BUFFINFO {
		_uint	iMaximumTick;
		_float	fTickInterval;
		_float	fBuffStrength;
	};
	typedef struct tagBuffDesc {
		_uint	iRemainingTick = { };
		_float	fRemainingTime = { };
	}BUFFDESC;
public:
	enum class BUFFID { FIRE, REGENERATION, END };
	typedef struct tagBuffEffects : public PARTOBJECT_DESC {
		function<void()>		funcEnterEvent[ENUM_CLASS(BUFFID::END)] = {};
		function<void(_float)>	funcActiveEvent[ENUM_CLASS(BUFFID::END)] = {};
		function<void()>		funcPassiveEvent[ENUM_CLASS(BUFFID::END)] = {};
		function<void()>		funcEndEvent[ENUM_CLASS(BUFFID::END)] = {};
	}BUFFEFFECTS;
private:
	static const BUFFINFO s_BuffInfo[ENUM_CLASS(BUFFID::END)];

private:
	CBuffPart(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CBuffPart(const CBuffPart& rhs);
	virtual ~CBuffPart() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_Shadow() override;
public:
	HRESULT Push_Buff(BUFFID eID);

private:
	BUFFDESC m_Buffs[ENUM_CLASS(BUFFID::END)] = {};

	function<void()>		m_funcEnterEvent[ENUM_CLASS(BUFFID::END)]		= {};
	function<void(_float)>	m_funcActiveEvent[ENUM_CLASS(BUFFID::END)]		= {};
	function<void()>		m_funcPassiveEvent[ENUM_CLASS(BUFFID::END)]		= {};
	function<void()>		m_funcEndEvent[ENUM_CLASS(BUFFID::END)]			= {};

private:
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources();
private:
	HRESULT Apply_Buff(_float fTimeDelta);

public:
	static CBuffPart* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CBuffPart* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END