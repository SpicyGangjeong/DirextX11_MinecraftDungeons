#pragma once

#include "Skill.h"

NS_BEGIN(Client)

class CSkill_Empty final : public CSkill
{
	typedef struct tagSkillDesc_Empty : public CSkill::SKILLDESC {
	}SKILLDESC_EMPTY;
protected:
	CSkill_Empty(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CSkill_Empty() = default;
	NO_COPY(CSkill_Empty)

public:
	virtual void Update(_float fTimeDelta) override;

private:
	virtual HRESULT Initialize(void* pArg) override;

public:
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END