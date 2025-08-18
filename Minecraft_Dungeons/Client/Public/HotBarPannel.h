#pragma once

#include "Client_Define.h"
#include "Pannel.h"

NS_BEGIN(Engine)
class CTexture;
class CShader;
class CVIBuffer_Rect;
class CUIButton;
NS_END

NS_BEGIN(Client)

class CHotBarPannel final : public CPannel
{
private:
	CHotBarPannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CHotBarPannel(const CHotBarPannel& rhs);
	virtual ~CHotBarPannel() = default;

public:
	virtual void UI_Priority_Update(_float fTimeDelta) override;
	virtual void UI_Update(_float fTimeDelta) override;
	virtual void UI_Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual _string GetType() const override { return "HotBar_Pannel"; }
	void Check_Stance();

private:
	CTexture* m_pTextureCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	CUIButton* m_pUIButtonCom = { nullptr };
	pair<CPannel*, CPannel*> m_PairSkillPannels_PTR = { nullptr, nullptr };
	pair<_float2, _float2> m_PairSkillPannels_fPos = {};
	pair<_float2, _float2> m_PairSkillPannels_fScale = {};

	_int m_iCurrentStance = { -1 };
private:
	virtual HRESULT			Bind_ShaderResources() override;
	virtual HRESULT			Ready_Components(void* pArg) override;
	virtual HRESULT			Initialize_Prototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual HRESULT			Organize_UI() override;

public:
	static CHotBarPannel* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END