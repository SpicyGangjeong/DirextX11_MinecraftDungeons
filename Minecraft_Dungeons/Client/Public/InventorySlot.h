#pragma once

#include "Client_Define.h"
#include "Pannel.h"

NS_BEGIN(Engine)
class CShader;
class CVIBuffer_Rect;
class CUIButton;
class CFontObject_UI;
NS_END

NS_BEGIN(Client)

class CInventorySlot final : public CPannel
{
public:
	typedef struct tagInventorySlotDesc : public CUIObject::UIOBJECT_DESC {
		_uint iIndex = { UINT_MAX };
		_uint iRow = { UINT_MAX };
		_uint iCol = { UINT_MAX };
	}INVENTORYSLOTDESC;
private:
	CInventorySlot(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CInventorySlot(const CInventorySlot& rhs);
	virtual ~CInventorySlot() = default;

public:
	virtual void UI_Priority_Update(_float fTimeDelta) override;
	virtual void UI_Update(_float fTimeDelta) override;
	virtual void UI_Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual _string GetType() const override { return "InventorySlot_Pannel"; }
	virtual void Designate_Item(class CItem** ppItem);
	_bool Compare(const CInventorySlot& rhs) const;
	_bool Get_ItemSlotIndex();

private:
	class CItem** m_pItem = { nullptr };
	CShader* m_pShaderCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	CUIButton* m_pUIButtonCom = { nullptr };
	CFontObject_UI* m_pNumFont = { nullptr };

	_uint m_iRow = {};
	_uint m_iCol = {};
	_uint m_iIndex = {};

private:
	virtual HRESULT			Bind_ShaderResources() override;
	virtual HRESULT			Ready_Components(void* pArg) override;
	virtual HRESULT			Initialize_Prototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual HRESULT			Organize_UI() override;
	void RollBackInitialPos();
	void DropItemSlot();

public:
	static CInventorySlot* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END