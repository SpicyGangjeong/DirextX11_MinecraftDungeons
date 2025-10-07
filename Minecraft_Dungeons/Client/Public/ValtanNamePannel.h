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

class CValtanNamePannel final : public CPannel
{
public:
	typedef struct tagValtanName_Desc : public UIOBJECT_DESC
	{
		_string* pBossName = { };
	}VALTANNAME_DESC;
private:
	CValtanNamePannel(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CValtanNamePannel(const CValtanNamePannel& rhs);
	virtual ~CValtanNamePannel() = default;

public:
	virtual void UI_Priority_Update(_float fTimeDelta) override;
	virtual void UI_Update(_float fTimeDelta) override;
	virtual void UI_Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual _string GetType() const override { return "CValtanNamePannel"; }

private:
	CTexture* m_pTextureCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };
	CVIBuffer_Rect* m_pVIBufferCom = { nullptr };
	_wstring wstrBossName = { };
	_float2 m_vTextPosition = {  };

private:
	virtual HRESULT			Bind_ShaderResources() override;
	virtual HRESULT			Ready_Components(void* pArg) override;
	virtual HRESULT			Initialize_Prototype() override;
	virtual HRESULT			Initialize(void* pArg) override;
	virtual HRESULT			Organize_UI() override;

public:
	static CValtanNamePannel* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END