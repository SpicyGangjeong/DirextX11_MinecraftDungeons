#pragma once

#include "Skill.h"

NS_BEGIN(Client)

class CSkill_Potion final : public CSkill
{
public:
	typedef struct tagSkill_Potion_DESC : public CSkill::SKILLDESC {
	}Skill_Potion_DESC;
protected:
	CSkill_Potion(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CSkill_Potion() = default;
	NO_COPY(CSkill_Potion)

public:
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT UseSkill()override;

private:
	virtual HRESULT Initialize_Prototype(void* pArg) override;

public:
	static CSkill_Potion* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END