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


class CVerticalButton final : public CPannel
{
public:
	typedef struct tagVerticalSliderButtonDesc : public CUIObject::UIOBJECT_DESC {
		_int iMinPosY{};
		_int iMaxPosY{};
	}VERTICALSLIDERBUTTON_DESC;
private:
	CVerticalButton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CVerticalButton(const CVerticalButton& rhs);
	virtual ~CVerticalButton() = default;

public:
	virtual void UI_Priority_Update(_float fTimeDelta) override;
	virtual void UI_Update(_float fTimeDelta) override;
	virtual void UI_Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual _string GetType() const override { return "VerticalButton_Pannel"; }
	_float Get_Ratio() { return m_fRatio; }

private:
	CUIButton* m_pUIButtonCom = { nullptr };
	CTexture* m_pTextureCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };

	_uint	m_iTextureIndex = { 1 };

	_int m_iButtonMinPos = {};
	_int m_iButtonMaxPos = {};
	_float m_fRatio = { 1.f };

private:
	virtual HRESULT			Bind_ShaderResources() override;
	virtual HRESULT			Ready_Components(void* pArg) override;
	virtual HRESULT			Initialize_Prototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual HRESULT			Organize_UI() override;
	void MovePosY(_float fMoveY);

public:
	static CVerticalButton* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END