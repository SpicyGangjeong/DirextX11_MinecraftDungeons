#pragma once

#include "Skill.h"

NS_BEGIN(Client)

class CSkill_RageSpear final : public CSkill
{
public:
	typedef struct tagSkill_RageSpear_DESC : public CSkill::SKILLDESC {
	}Skill_RageSpear_DESC;
protected:
	CSkill_RageSpear(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CSkill_RageSpear() = default;
	NO_COPY(CSkill_RageSpear)

public:
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT UseSkill()override;

private:
	virtual HRESULT Initialize_Prototype(void* pArg) override;

public:
	static CSkill_RageSpear* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END