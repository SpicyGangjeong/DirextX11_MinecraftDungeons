#pragma once
#include "Client_Define.h"
#include "PartObject.h"

NS_BEGIN(Client)

class CBody_Spawner : public CPartObject
{
public:
	typedef struct tagBody_Spawner_Desc : public CPartObject::PARTOBJECT_DESC
	{
		const size_t* pParentState = { nullptr };
	}Body_Spawner_DESC;
private:
	CBody_Spawner(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CBody_Spawner(const CBody_Spawner& rhs);
	virtual ~CBody_Spawner() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_Shadow() override;
	virtual void OnCollision(CGameObject* pOther = nullptr)override;
	virtual void OnHit(CGameObject* pOther, CGameObject* pCaller = nullptr)override;
private:
	HRESULT Bind_ShaderResources() override;
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual HRESULT	Ready_Components(void* pArg)override;

	CModel*			m_pModelCom = { nullptr };
	CShader*		m_pShaderCom = { nullptr };
	const size_t*	m_pParentState = { nullptr };
	_bool			m_isAnimFinish = { false };
	_bool			m_bRimLight = { false };



public:
	static CBody_Spawner* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CBody_Spawner* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};


NS_END