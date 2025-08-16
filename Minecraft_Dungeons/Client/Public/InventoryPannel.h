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

class CInventoryPannel final : public CPannel
{
private:
	CInventoryPannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CInventoryPannel(const CInventoryPannel& rhs);
	virtual ~CInventoryPannel() = default;

public:
	virtual void UI_Priority_Update(_float fTimeDelta) override;
	virtual void UI_Update(_float fTimeDelta) override;
	virtual void UI_Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual _string GetType() const override { return "InventoryPannel"; }

private:
	CTexture* m_pTextureCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	CUIButton* m_pUIButtonCom = { nullptr };
	RECT	m_rcSlotArea = {};
	_float m_fInterval = {};

	class CInventorySlot* m_pSlots[INVEN_SIZE] = { nullptr };

private:
	virtual HRESULT			Bind_ShaderResources() override;
	virtual HRESULT			Ready_Components(void* pArg) override;
	virtual HRESULT			Initialize_Prototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual HRESULT			Organize_UI() override;

public:
	static CInventoryPannel* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END