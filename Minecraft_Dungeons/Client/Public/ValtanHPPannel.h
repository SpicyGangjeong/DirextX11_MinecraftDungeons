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

class CValtanHPPannel final : public CPannel
{
public:
	typedef struct tagValtanHPBoard_Desc : public UIOBJECT_DESC
	{
		_string strBossName = { };
		_int* pHpMax = { nullptr };
		_int* pHpCurrent = { nullptr };
	}VALTANHPBOARD_DESC;
private:
	CValtanHPPannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CValtanHPPannel(const CValtanHPPannel& rhs);
	virtual ~CValtanHPPannel() = default;

public:
	virtual void UI_Priority_Update(_float fTimeDelta) override;
	virtual void UI_Update(_float fTimeDelta) override;
	virtual void UI_Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual _string GetType() const override { return "CValtanHPPannel"; }

private:
	CTexture* m_pTextureCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	CUIProgressBar* m_pUIProgressBar = { nullptr };
	_int* m_pHpMax = { nullptr };
	_int* m_pHpCurrent = { nullptr };
	_float4x4	m_matSub = {};
private:
	virtual HRESULT			Bind_ShaderResources() override;
	virtual HRESULT			Ready_Components(void* pArg) override;
	virtual HRESULT			Initialize_Prototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual HRESULT			Organize_UI(_string& strBossName) ;
	virtual HRESULT			Organize_UI() override;

public:
	static CValtanHPPannel* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;

};

NS_END