#pragma once
#include "Editor_Define.h"
#include "GameObject.h"

NS_BEGIN(Editor)

class CEffectObject final : public CGameObject
{
public:
	typedef struct tagEffectDesc {
		CMesh* pMeshCom = { nullptr };
	}EFFECT_DESC;
protected:
	CEffectObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectObject(const CEffectObject& rhs);
	virtual ~CEffectObject() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

protected:
	CTexture* m_pDiffuseTextureCom = { nullptr };
	CTexture* m_pMaskingTextureCom = { nullptr };
	CMesh* m_pMeshCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };

	_float3		m_vScale = { 1.f, 1.f, 1.f };
	_float3		m_vTranslation = { };
	_float3		m_vDegrees = { };
	_float		m_fAccumulatedTIme = { 0.f };
protected:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Bind_ShaderResources() override;
	HRESULT Ready_Components(void* pArg);

public:
	static CEffectObject* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectObject* Clone(void* pArg, CGameObject* pOwner);
	virtual void Free();

	// CGameObject을(를) 통해 상속됨
	void Describe_Entity() override;
};

NS_END