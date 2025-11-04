#pragma once

#include "Client_Define.h"
#include "PartObject.h"

NS_BEGIN(Engine)
class CModel;
class CShader;
NS_END

NS_BEGIN(Client)

class CWeapon_Valtan final : public CPartObject
{
public:
	typedef struct tagWeapon_Valtan_Desc : public CPartObject::PARTOBJECT_DESC
	{
		const _float4x4* pSocketMatrix = { nullptr };
	}Weapon_Valtan_DESC;
private:
	CWeapon_Valtan(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CWeapon_Valtan(const CWeapon_Valtan& rhs);
	virtual ~CWeapon_Valtan() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_Shadow() override;

	_uint* Get_MeshIndexPtr();

private:
	_uint			m_iMeshIndex = { 3 };
	CModel*			m_pModelCom = { nullptr };
	CShader*		m_pShaderCom = { nullptr };
	_bool			m_bRimLight = { true };
	_float			m_fRimLightPower = { 1.8f };
	_float			m_fRimLightStrength = { 1.1f };
	_float3			m_vRimLightColor = { 54.f / 255.f, 194.f / 255.f, 132.f / 255.f };

private:
	const _float4x4* m_pSocketMatrix = { nullptr };

private:
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources();

public:
	static CWeapon_Valtan* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CWeapon_Valtan* Clone(void* pArg, class CGameObject* pOWner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END