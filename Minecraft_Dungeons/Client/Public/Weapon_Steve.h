#pragma once

#include "Client_Define.h"
#include "PartObject.h"

NS_BEGIN(Engine)
class CModel;
class CShader;
NS_END

NS_BEGIN(Client)

class CWeapon_Steve final : public CPartObject
{
public:
	typedef struct tagWeapon_Steve_Desc : public CPartObject::PARTOBJECT_DESC
	{
		const _float4x4* pSocketMatrix = { nullptr };
		const STANCE* pStance = { nullptr };
	}Weapon_Steve_DESC;
private:
	CWeapon_Steve(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CWeapon_Steve(const CWeapon_Steve& rhs);
	virtual ~CWeapon_Steve() = default;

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
	static CWeapon_Steve* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CWeapon_Steve* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END