#pragma once

#include "Client_Define.h"
#include "PartObject.h"

NS_BEGIN(Engine)
class CModel;
class CShader;
NS_END

NS_BEGIN(Client)

class CWeapon_Reaper final : public CPartObject
{
public:
	typedef struct tagWeapon_Reaper_Desc : public CPartObject::PARTOBJECT_DESC
	{
		const _float4x4* pSocketMatrix = { nullptr };
		const STANCE* pStance = { nullptr };
	}Weapon_Reaper_DESC;
private:
	CWeapon_Reaper(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CWeapon_Reaper(const CWeapon_Reaper& rhs);
	virtual ~CWeapon_Reaper() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_Shadow() override;

private:
	CModel* m_pModelCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };
	CVIBuffer_Trail* m_pTrailCom = { nullptr };

private:
	const STANCE* m_pStance = { nullptr };
	const _float4x4* m_pSocketMatrix = { nullptr };

private:
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources();

public:
	static CWeapon_Reaper* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CWeapon_Reaper* Clone(void* pArg, class CGameObject* pOWner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END