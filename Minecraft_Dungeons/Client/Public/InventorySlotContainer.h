#pragma once

#include "Client_Define.h"
#include "Pannel.h"

NS_BEGIN(Engine)
class CTexture;
class CShader;
class CVIBuffer_Rect;
NS_END

NS_BEGIN(Client)
class CInventorySlot;

class CInventorySlotContainer final : public CPannel
{
private:
	CInventorySlotContainer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CInventorySlotContainer(const CInventorySlotContainer& rhs);
	virtual ~CInventorySlotContainer() = default;

public:
	virtual void UI_Priority_Update(_float fTimeDelta) override;
	virtual void UI_Update(_float fTimeDelta) override;
	virtual void UI_Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual _string GetType() const override { return "InventorySlotContainer"; }
	void Calc_RenderStartingPos(_float fRatio);
	CInventorySlot* CheckMouseInSlot(CInventorySlot* pExceptSlot);

private:
	CTexture* m_pTextureCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };

	_float	m_fMinPosY = {};
	_float	m_fMaxPosY = {};
	_float	m_fRenderStartPosY = {};
	RECT	m_rcScissor = {};
	CInventorySlot* m_pSlots[INVEN_SIZE] = { nullptr };

private:
	virtual HRESULT			Bind_ShaderResources() override;
	virtual HRESULT			Ready_Components(void* pArg) override;
	virtual HRESULT			Initialize_Prototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual HRESULT			Organize_UI() override;
	void Calc_ScissoringRect();

public:
	static CInventorySlotContainer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END