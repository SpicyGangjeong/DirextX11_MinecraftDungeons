#pragma once

#include "Skill.h"

NS_BEGIN(Client)

class CSkill_ShadowDot final : public CSkill
{
public:
	typedef struct tagSkill_ShadowDot_DESC : public CSkill::SKILLDESC {
	}Skill_ShadowDot_DESC;
protected:
	CSkill_ShadowDot(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CSkill_ShadowDot() = default;
	NO_COPY(CSkill_ShadowDot)

public:
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT UseSkill()override;

private:
	virtual HRESULT Initialize_Prototype(void* pArg) override;

public:
	static CSkill_ShadowDot* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END