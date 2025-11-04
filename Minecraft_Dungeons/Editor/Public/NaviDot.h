#pragma once

#include "Editor_Define.h"
#include "GameObject.h"

NS_BEGIN(Engine)
class CTexture;
class CShader;
NS_END

NS_BEGIN(Editor)

class CNaviDot final : public CGameObject
{
public:
	typedef struct tagNaviDot_Desc {
		_float3 vNewPos;
	}NAVIDOT_DESC;
private:
	CNaviDot(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CNaviDot(const CNaviDot& rhs);
	virtual ~CNaviDot() = default;

public:
	_bool Compare_Coord(const _float3& pOther) const;
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	HRESULT SaveAsBinary(HANDLE hFile, DWORD& dwByte);
	void ExternKeyInput();
	void Toggle_VisibleDot();

	HRESULT Set_Dead();
	void Highlight(_uint i);

private:
	CVIBuffer_CellDot*	m_pVIBufferCom = { nullptr };
	CTexture*			m_pTextureCom = { nullptr };
	CShader*			m_pShaderCom = { nullptr };
	_float				m_vNewPos[3] = {};
	_uint				m_iTexIndex = 0;
	_bool				m_bVisible = { true };
private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT Ready_Components(void* pArg) override;
	virtual HRESULT Bind_ShaderResources() override;

public:
	static CNaviDot* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END