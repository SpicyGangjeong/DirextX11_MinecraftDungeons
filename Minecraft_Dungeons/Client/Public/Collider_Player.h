#pragma once

#include "Client_Define.h"
#include "PartObject.h"

NS_BEGIN(Engine)
class CModel;
class CShader;
NS_END

NS_BEGIN(Client)

class CCollider_Player final : public CPartObject
{
public:
	typedef struct tagCollider_Player_Desc : public CPartObject::PARTOBJECT_DESC
	{
		const size_t* pParentState = { nullptr };
	}Collider_Player_DESC;
private:
	CCollider_Player(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CCollider_Player(const CCollider_Player& rhs);
	virtual ~CCollider_Player() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CModel* m_pModelCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };

private:
	const				size_t* m_pParentState = { nullptr };
	_bool				m_isAnimFinish = { false };

private:
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources();

public:
	static CCollider_Player* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CCollider_Player* Clone(void* pArg, class CGameObject* pOWner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END