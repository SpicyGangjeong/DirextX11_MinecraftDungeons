#pragma once

#include "Editor_Define.h"
#include "EffectGroup.h"

NS_BEGIN(Engine)
NS_END

NS_BEGIN(Editor)

class CEffectGroup_Valtan_StrikeField final : public CEffectGroup
{
private:
	CEffectGroup_Valtan_StrikeField(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectGroup_Valtan_StrikeField(const CEffectGroup_Valtan_StrikeField& rhs);
	virtual ~CEffectGroup_Valtan_StrikeField() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;

private:
	class CEffectParts* m_pCirclePurplePart = { nullptr };
	class CEffectParts* m_pCrashPart = { nullptr };
	class CEffectParts* m_pDebrisPart[4] = { nullptr, };
	_uint m_iClippingTextureIndex_Crash = { 0 };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Ready_PartObjects();
	HRESULT Ready_Subparts();

	virtual void Additional_BlendingShaderResources(CEffectParts* pPart) override;
	void Additional_BlendingShaderResources_Crash(CEffectParts* pPart) ;

public:
	static CEffectGroup_Valtan_StrikeField* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CGameObject* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END