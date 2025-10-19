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
	_uint m_iMeshIndex = { 3 };
	CModel* m_pModelCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };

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