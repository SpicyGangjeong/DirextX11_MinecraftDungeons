#pragma once

#include "Client_Define.h"
#include "GameObject.h"

NS_BEGIN(Engine)
class CFSMPart;
NS_END

NS_BEGIN(Client)

class CAttack_TrailObject final : public CGameObject
{
public:
	typedef struct tagTrailDesc {
		_float3 vPos = {};
		_uint iIndexDiffuseTexture = {};
		_uint iIndexMaskingTexture = {};
		_float4 vTrailHigh = {};
		_float4 vTrailLow = {};
	}TRAILDESC;
private:
	CAttack_TrailObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CAttack_TrailObject(const CAttack_TrailObject& rhs);
	virtual ~CAttack_TrailObject() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_Shadow() override;

	void Push_NextMatrix(_fmatrix matNext);

private:
	CTexture*	m_pTextureCom = { nullptr };
	CShader*	m_pTrailShaderCom = { nullptr };
	CTrail*		m_pTrailCom = { nullptr };

	_uint m_iIndexDiffuseTexture = {};
	_uint m_iIndexMaskingTexture = {};
	_bool m_bMatrixPushed = { false };
private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources();

public:
	static CAttack_TrailObject* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CAttack_TrailObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END