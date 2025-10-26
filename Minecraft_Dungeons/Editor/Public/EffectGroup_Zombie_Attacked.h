#pragma once

#include "Editor_Define.h"
#include "EffectGroup.h"

NS_BEGIN( Engine )
class CEffectParts;
class CParticlePart;
NS_END

NS_BEGIN( Editor )

class CEffectGroup_Zombie_Attacked final : public CEffectGroup {
	private:
	CEffectGroup_Zombie_Attacked( ID3D11Device* pDevice, ID3D11DeviceContext* pContext );
	CEffectGroup_Zombie_Attacked( const CEffectGroup_Zombie_Attacked& rhs );
	virtual ~CEffectGroup_Zombie_Attacked() = default;

	public:
	virtual void Priority_Update( _float fTimeDelta ) override;
	virtual void Update( _float fTimeDelta ) override;
	virtual void Late_Update( _float fTimeDelta ) override;

	private:
	CParticlePart* m_pAttackedPart = { nullptr };

	private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize( void* pArg ) override;
	HRESULT Ready_Components( void* pArg );
	HRESULT Ready_PartObjects( void* pArg );
	HRESULT Ready_Subparts();

	virtual void Additional_BlendingShaderResources( CEffectParts* pPart ) override;

	public:
	static CEffectGroup_Zombie_Attacked* Create( ID3D11Device* pDevice, ID3D11DeviceContext* pContext );
	virtual CGameObject* Clone( void* pArg, class CGameObject* pOwner ) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END