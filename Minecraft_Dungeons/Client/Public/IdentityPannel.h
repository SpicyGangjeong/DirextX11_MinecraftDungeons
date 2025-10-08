#pragma once

#include "Client_Define.h"
#include "Pannel.h"

NS_BEGIN(Engine)
class CTexture;
class CShader;
class CVIBuffer_Rect;
NS_END

NS_BEGIN(Client)

class CIdentityPannel final : public CPannel
{
private:
	CIdentityPannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CIdentityPannel(const CIdentityPannel& rhs);
	virtual ~CIdentityPannel() = default;

public:
	virtual void UI_Priority_Update(_float fTimeDelta) override;
	virtual void UI_Update(_float fTimeDelta) override;
	virtual void UI_Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual _string GetType() const override { return "IdentityPannel"; }

private:
	CTexture*				m_pTextureCom_Fog = { nullptr };
	CTexture*				m_pTextureCom_Head = { nullptr };
	CTexture*				m_pTextureCom_Extra = { nullptr };
	CShader*				m_pShaderCom = { nullptr };
	CVIBuffer_Rect*			m_pVIBufferCom = { nullptr };
private:
	_int					m_iLoadingMax_Fog = { 39 };
	_float					m_fDeltaU_Fog = { };
	_float					m_fDeltaV_Fog = { };
	_float					m_fAspect_Fog = { };
	_int					m_iIndexU_Fog = { };
	_int					m_iIndexV_Fog = { };
private:
	_int					m_iLoadingMax_Head = { 22 };
	_float					m_fDeltaU_Head = { };
	_float					m_fDeltaV_Head = { };
	_float					m_fAspect_Head = { };
	_int					m_iIndexU_Head = { };
	_int					m_iIndexV_Head = { };
private:
	_float4x4				m_matHead = {};
	_float4x4				m_matMask = {};
	_float4x4				m_matBarBackground = {};
	
private:
	virtual HRESULT			Bind_ShaderResources() override;
	HRESULT					Bind_ShaderResources_Head();
	virtual HRESULT			Ready_Components(void* pArg) override;
	virtual HRESULT			Initialize_Prototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual HRESULT			Organize_UI() override;

public:
	static CIdentityPannel* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END