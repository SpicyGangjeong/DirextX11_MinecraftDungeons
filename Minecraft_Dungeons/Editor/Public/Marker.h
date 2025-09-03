#pragma once

#include "Editor_Define.h"

#include "GameObject.h"

NS_BEGIN(Engine)
class CModel;
class CShader;
NS_END

NS_BEGIN(Editor)

class CMarker final : public CGameObject
{
public:
	typedef struct tagMarkerDesc {
		_bool		bSizable = { false };
		_bool		bTriggerable = { false };
		_bool		bHostile = { false };
		_bool		bMovable = { true };
		_float3		vPosition = { };
		_int		vInitial_SPIN[3] = { 0, 0, 0 };
		_int		iUnitCode = { 0 };
		_int		iUnitDescribe = { 0 };
		_uint		iAdditionalInfoByteSize = { 0 };
		void*		pArgs = { nullptr };
	}MARKER_DESC;
private:
	CMarker(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CMarker(const CMarker& rhs);
	virtual ~CMarker() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CModel* m_pModelCom = { nullptr };
	CShader* m_pShaderCom = { nullptr };
	MARKER_DESC m_Desc = {};
private:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources() override;

public:
	static CMarker* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CMarker* CopyTemplateMarker(_float3& vPosition);
	virtual CMarker* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;

	void Describe_Entity() override;
};

NS_END