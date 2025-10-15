#pragma once

#include "Editor_Define.h"
#include "ContainerObject.h"

NS_BEGIN(Engine)
NS_END

NS_BEGIN(Editor)

class CEffectGroup abstract : public CContainerObject
{
public:
	typedef struct tagEffectGroup_Desc {

	}EffectGroup_DESC;
protected:
	CEffectGroup(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectGroup(const CEffectGroup& rhs);
	virtual ~CEffectGroup() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual void OnCollision(CGameObject* pOther = nullptr) override;
	virtual void OnHit(CGameObject* pOther, CGameObject* pCaller = nullptr) override;

protected:
	CTexture*	m_pClippingTextureCom = { nullptr };
	_float		m_fRatio = 0.f;
	_float		m_fAccumulatedTime = { 0.f };
	_float		m_fMaximumLifeTime = { 0.f };
	_int		m_iClippingTextureIndex = { -1 };

protected:
	virtual HRESULT Bind_ShaderResources() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	void Update_MaximumLifeTime(_float fTime);
	virtual void Additional_BlendingShaderResources(class CEffectParts* pEndedPart);
public:
	virtual void Free() override;
};

NS_END