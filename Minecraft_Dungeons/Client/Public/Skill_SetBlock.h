#pragma once

#include "Skill.h"

NS_BEGIN(Client)

class CSkill_SetBlock final : public CSkill
{
public:
	typedef struct tagSkillDesc_SetBlock : public CSkill::SKILLDESC {
	}SKILLDESC_SetBlock;
protected:
	CSkill_SetBlock(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CSkill_SetBlock() = default;
	NO_COPY(CSkill_SetBlock)

public:
	virtual void Update(_float fTimeDelta) override;

private:
	virtual HRESULT Initialize(void* pArg) override;

public:
	static CSkill_SetBlock* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END