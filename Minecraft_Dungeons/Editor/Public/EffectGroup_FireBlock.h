#pragma once

#include "Editor_Define.h"
#include "EffectGroup.h"

NS_BEGIN(Engine)
class CEffectParts;
class CParticlePart;
NS_END

NS_BEGIN(Editor)

class CEffectGroup_FireBlock final : public CGameObject
{
private:
	CEffectGroup_FireBlock(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectGroup_FireBlock(const CEffectGroup_FireBlock& rhs);
	virtual ~CEffectGroup_FireBlock() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render();
	virtual HRESULT Render_Blur();

private:
	CModel*		m_pModelCom = { nullptr };
	CShader*	m_pShaderCom = { nullptr };
	ID3D11ShaderResourceView* m_pFireTextureCom = { nullptr };

	_uint	m_iIndexV = 0;
	_uint	m_iIndexU = 0;
	_float	m_fDeltaU = 0.f;
	_float	m_fDeltaV = 0.03125f;

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);

public:
	static CEffectGroup_FireBlock* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;

	// CGameObject을(를) 통해 상속됨
	HRESULT Bind_ShaderResources() override;
};

NS_END