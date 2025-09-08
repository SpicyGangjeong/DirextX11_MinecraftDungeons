#pragma once

#include "Client_Define.h"
#include "Pannel.h"

NS_BEGIN(Engine)
class CTexture;
class CShader;
class CVIBuffer_Rect;
class CUIProgressBar;
NS_END

NS_BEGIN(Client)

class CIdentityProgressBar final : public CPannel
{
private:
	CIdentityProgressBar(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CIdentityProgressBar(const CIdentityProgressBar& rhs);
	virtual ~CIdentityProgressBar() = default;

public:
	virtual void UI_Priority_Update(_float fTimeDelta) override;
	virtual void UI_Update(_float fTimeDelta) override;
	virtual void UI_Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual _string GetType() const override { return "CIdentityProgressBar"; }

private:
	CTexture* m_pTextureCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	CUIProgressBar* m_pUIProgressBar = { nullptr };
	_float	m_fValue = { 0.f };
	_float m_fRealSize = { 0.f };
	_uint					m_iLoadingNum = 0;
	_uint					m_iLoadingMax = 2;

private:
	virtual HRESULT			Bind_ShaderResources() override;
	virtual HRESULT			Ready_Components(void* pArg) override;
	virtual HRESULT			Initialize_Prototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual HRESULT			Organize_UI() override;

public:
	static CIdentityProgressBar* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END