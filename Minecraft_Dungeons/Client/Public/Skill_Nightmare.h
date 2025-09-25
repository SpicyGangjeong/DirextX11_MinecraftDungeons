#pragma once

#include "Skill.h"

NS_BEGIN(Client)

class CSkill_Nightmare final : public CSkill
{
public:
	typedef struct tagSkill_NightMare_DESC : public CSkill::SKILLDESC {
	}Skill_NightMare_DESC;
protected:
	CSkill_Nightmare(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CSkill_Nightmare() = default;
	NO_COPY(CSkill_Nightmare)

public:
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT UseSkill()override;

private:
	virtual HRESULT Initialize_Prototype(void* pArg) override;

public:
	static CSkill_Nightmare* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END