#pragma once

#include "Skill.h"

NS_BEGIN(Client)

class CSkill_Empty final : public CSkill
{
	typedef struct tagSkill_Empty_DESC : public CSkill::SKILLDESC {
	}Skill_Empty_DESC;
protected:
	CSkill_Empty(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CSkill_Empty() = default;
	NO_COPY(CSkill_Empty)

public:
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT UseSkill()override;

private:
	virtual HRESULT Initialize_Prototype(void* pArg) override;

public:
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END