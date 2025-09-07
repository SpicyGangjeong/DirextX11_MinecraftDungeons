#pragma once

#include "Editor_Define.h"
#include "PartObject.h"

NS_BEGIN(Engine)
class CModel;
class CShader;
NS_END

NS_BEGIN(Editor)

class CBody_Reaper final : public CPartObject
{
public:
	typedef struct tagBody_Reaper_Desc : public CPartObject::PARTOBJECT_DESC
	{
		const _uint* pParentState = { nullptr };
	}Body_Reaper_DESC;
private:
	CBody_Reaper(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CBody_Reaper(const CBody_Reaper& rhs);
	virtual ~CBody_Reaper() = default;

public:
	_bool isFinish_Att();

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
	const _uint*		m_pParentState = { nullptr };
	_bool				m_isAnimFinish = { false };

private:
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources();

public:
	static CBody_Reaper* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CBody_Reaper* Clone(void* pArg, class CGameObject* pOWner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END