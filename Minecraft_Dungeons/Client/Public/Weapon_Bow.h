#pragma once

#include "Client_Define.h"
#include "PartObject.h"

NS_BEGIN(Engine)
class CModel;
class CShader;
NS_END

NS_BEGIN(Client)

class CWeapon_Bow final : public CPartObject
{
public:
	typedef struct tagWeapon_Bow_Desc : public CPartObject::PARTOBJECT_DESC
	{
		const _float4x4* pSocketMatrix = { nullptr };
	}Weapon_Bow_DESC;
private:
	CWeapon_Bow(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CWeapon_Bow(const CWeapon_Bow& rhs);
	virtual ~CWeapon_Bow() = default;

public:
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
	_bool			m_bRimLight = { false };
private:
	const _float4x4* m_pSocketMatrix = { nullptr };

private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources();

public:
	static CWeapon_Bow* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CWeapon_Bow* Clone(void* pArg, class CGameObject* pOWner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END