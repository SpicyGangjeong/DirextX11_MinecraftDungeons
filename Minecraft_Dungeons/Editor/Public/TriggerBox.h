#pragma once

#include "Editor_Define.h"

#include "GameObject.h"

NS_BEGIN(Engine)
class CVIBuffer_Cube;
class CShader;
NS_END

NS_BEGIN(Editor)

class CTriggerBox final : public CGameObject
{
public:
	typedef struct tagTriggerBox {
		_string strTriggerName;
		_string strEventName;
	}TRIGGERBOX_DESC;
private:
	CTriggerBox(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CTriggerBox(const CTriggerBox& rhs);
	virtual ~CTriggerBox() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	HRESULT SaveAsBinary(HANDLE hFile, DWORD& dwByte);
	HRESULT LoadAsBinary(HANDLE hFile, DWORD& dwByte);


private:
	_string m_strTriggerName = {};
	_string m_strEventName = {};
	CVIBuffer_Cube* m_pVIBufferCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources() override;

public:
	static CTriggerBox* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CTriggerBox* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END