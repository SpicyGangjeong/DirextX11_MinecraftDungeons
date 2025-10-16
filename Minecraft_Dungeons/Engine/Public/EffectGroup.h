#pragma once

#include "Engine_Define.h"
#include "ContainerObject.h"

NS_BEGIN(Engine)

class ENGINE_DLL CEffectGroup abstract : public CContainerObject
{
public:
	typedef struct tagEffectGroup_Desc {
		_float3		vScale = { 1.f, 1.f, 1.f };
		_float3		vTranslation = { };
		_float3		vEulerRadian = { };
		_float		fMaximumLifeTime = { };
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

protected:
	queue<pair<_float, class CEffectParts*>> m_StartQueue = { };
	CTexture*	m_pClippingTextureCom = { nullptr };
	_float		m_fRatio = 0.f;
	_float		m_fAccumulatedTime = { 0.f };
	_float		m_fMaximumLifeTime = { 0.f };
	_int		m_iClippingTextureIndex = { -1 };

protected:
	virtual HRESULT Bind_ShaderResources() override;
	virtual HRESULT Initialize(void* pArg) ;
	HRESULT Ready_Components(void* pArg);
	virtual void Additional_BlendingShaderResources(class CEffectParts* pDestPart);
	_bool PredicateStartTime(pair<_float, class CEffectParts*> pairA, pair<_float, class CEffectParts*> pairB);

public:
	virtual void Free() override;
};

NS_END