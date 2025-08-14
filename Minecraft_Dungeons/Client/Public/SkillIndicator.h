#pragma once

#include "Client_Define.h"
#include "Pannel.h"

NS_BEGIN(Engine)
class CShader;
class CVIBuffer_Rect;
NS_END

NS_BEGIN(Client)

class CSkillIndicator final : public CPannel
{
public:
	typedef struct tagSkillDesc : public CUIObject::UIOBJECT_DESC {
		_int iInputKey = { -1 };
	}SKILLDESC;
private:
	CSkillIndicator(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CSkillIndicator(const CSkillIndicator& rhs);
	virtual ~CSkillIndicator() = default;

public:
	virtual void UI_Priority_Update(_float fTimeDelta) override;
	virtual void UI_Update(_float fTimeDelta) override;
	virtual void UI_Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual _string GetType() const override { return "SkillIndicator_Pannel"; }

	void Subscribe_Skill(class CSkill* pSkill);
	void DeSubscribe_Skill();

private:
	class CSkill* m_pAllocatedSkill = { nullptr };
	CShader* m_pShaderCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };

	_int m_iInputKey = { -1 };

private:
	virtual HRESULT			Bind_ShaderResources() override;
	virtual HRESULT			Ready_Components(void* pArg) override;
	virtual HRESULT			Initialize_Prototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual HRESULT			Organize_UI() override;

public:
	static CSkillIndicator* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END