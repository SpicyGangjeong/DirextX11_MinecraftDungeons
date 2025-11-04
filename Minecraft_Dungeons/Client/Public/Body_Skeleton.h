#pragma once
#include "PartObject.h"

NS_BEGIN(Engine)

NS_END

NS_BEGIN(Client)

class CBody_Skeleton final : public CPartObject
{
public:
	typedef struct tagBody_Skeleton_Desc : public CPartObject::PARTOBJECT_DESC
	{
		const size_t* pParentState = { nullptr };
	}Body_Skeleton_DESC;
private:
	CBody_Skeleton(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CBody_Skeleton(const CBody_Skeleton& rhs);
	virtual ~CBody_Skeleton() = default;

public:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_Blur() override;
	virtual HRESULT Render_Shadow() override;

private:
	CModel* m_pModelCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };

private:
	const size_t*	m_pParentState = { nullptr };
	_bool			m_isAnimFinish = { false };
	_bool			m_bRimLight = { false };

private:
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources();

public:
	static CBody_Skeleton* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CBody_Skeleton* Clone(void* pArg, class CGameObject* pOWner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END