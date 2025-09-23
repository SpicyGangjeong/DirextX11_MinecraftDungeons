#pragma once
#include "PartObject.h"

NS_BEGIN(Engine)

NS_END

NS_BEGIN(Client)

class CHPBoard final : public CPartObject
{
public:
	typedef struct tagHPBoard_Desc : public CPartObject::PARTOBJECT_DESC
	{
		_int* iHpMax = {};
		_int* iHpCurrent = {};
	}HPBoard_DESC;
private:
	CHPBoard(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CHPBoard(const CHPBoard& rhs);
	virtual ~CHPBoard() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CTexture*			m_pTextureCom = { nullptr };
	CShader*			m_pShaderCom = { nullptr };
	CVIBuffer_Rect*		m_pVIBufferCom = { nullptr };
	CUIProgressBar*		m_pUIProgressBar = { nullptr };
private:
	_int*				m_pHpMax = { nullptr };
	_int*				m_pHpCurrent = { nullptr };
	_float				m_fRealSize = { 0.f };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources();

public:
	static CHPBoard* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CHPBoard* Clone(void* pArg, class CGameObject* pOWner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END