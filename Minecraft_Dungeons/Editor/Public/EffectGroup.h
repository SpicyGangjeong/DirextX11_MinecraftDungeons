#pragma once

#include "Editor_Define.h"
#include "ContainerObject.h"

NS_BEGIN(Engine)
NS_END

NS_BEGIN(Editor)

class CEffectGroup final : public CContainerObject
{
public:
	typedef struct tagEffectGroup_Desc {

	}EffectGroup_DESC;
private:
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

private:
	_float m_fAccumulatedTime = { 0.f };
	_float m_fMaximumLifeTime = { 4.f };
	class CEffectParts* m_pCirclePurplePart = { nullptr };
	class CEffectParts* m_pCircleWhitePart = { nullptr };
	class CEffectParts* m_pDaggerPart = { nullptr };
	class CEffectParts* m_pShadowPart = { nullptr };
private:
	HRESULT Bind_ShaderResources() override;
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();
	HRESULT Ready_Subparts();

public:
	static CEffectGroup* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END