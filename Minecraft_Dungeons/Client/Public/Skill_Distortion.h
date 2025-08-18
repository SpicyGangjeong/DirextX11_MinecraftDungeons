#pragma once

#include "Skill.h"

NS_BEGIN(Client)

class CSkill_Distortion final : public CSkill
{
public:
	typedef struct tagSkillDesc_Distortion : public CSkill::SKILLDESC {
	}SKILLDESC_Distortion;
protected:
	CSkill_Distortion(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CSkill_Distortion() = default;
	NO_COPY(CSkill_Distortion)

public:
	virtual void Update(_float fTimeDelta) override;

private:
	virtual HRESULT Initialize(void* pArg) override;

public:
	static CSkill_Distortion* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, void* pArg);
	virtual void Free() override;
	virtual void Describe_Entity() override;
};

NS_END