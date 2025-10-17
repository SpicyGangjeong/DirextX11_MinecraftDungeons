#pragma once

#include "Engine_Define.h"
#include "ContainerObject.h"

NS_BEGIN(Engine)

class ENGINE_DLL CEffectGroup abstract : public CContainerObject
{
protected:
	struct compare_StartList {
		bool operator()(const pair<_float, class CEffectParts*>& a, const pair<_float, class CEffectParts*>& b) { return a.first < b.first; }
};
public:
	typedef struct tagEffectGroup_Desc {
		_float3		vScale = { 1.f, 1.f, 1.f };
		_float3		vTranslation = { };
		_float3		vEulerRadian = { };
		_float		fAnimDuration = { };
		_float		fMaximumLifeTime = { };
		_float		fPlaySpeed = { 1.f };
	}EFFECTGROUP_DESC;
protected:
	CEffectGroup(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectGroup(const CEffectGroup& rhs);
	virtual ~CEffectGroup() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) ;
	virtual void Update(_float fTimeDelta) ;
	virtual void Late_Update(_float fTimeDelta) ;
	virtual HRESULT Render() override;
	virtual void OnCollision(CGameObject* pOther = nullptr) override;
	virtual void OnHit(CGameObject* pOther, CGameObject* pCaller = nullptr) override;
	virtual void RegisterEffectParts(_float fStartTimeRatio, _float fMaximumLifeTime, class CEffectParts* pDestPart);
	HRESULT Binding_DisolvingResource(CShader* pShader);

protected:
	list<pair<_float, class CEffectParts*>> m_StartList = { };
	CTexture*	m_pClippingTextureCom = { nullptr };
	CTexture*	m_pDisolvingTextureCom = { nullptr };
	_float		m_fRatio = 0.f;
	_float		m_fAccumulatedTime = { 0.f };
	_float		m_fMaximumLifeTime = { 0.f };
	_float		m_fAnimDuration = { 0.f };
	_float		m_fPlaySpeed = { 1.f };
	_int		m_iClippingTextureIndex = { -1 };
	_int		m_iDisolvingTextureIndex = { -1 };

protected:
	virtual HRESULT Bind_ShaderResources() override;
	virtual HRESULT Initialize(void* pArg) ;
	HRESULT Ready_Components(void* pArg);
	virtual void Additional_BlendingShaderResources(class CEffectParts* pDestPart);

public:
	virtual void Free() override;
};

NS_END