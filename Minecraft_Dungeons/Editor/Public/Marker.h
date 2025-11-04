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
	enum class MONSTER_DESC {
		SKELECTON,
		ZOMBIE,
		VALTAN,
		REDSTONEMONSTROSITY,
	};
private:
	CMarker(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CMarker(const CMarker& rhs);
	virtual ~CMarker() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;
	virtual HRESULT Render_Blur() override;
	const MARKER_DESC* Get_MarkerDesc();
	void SubtractIndex();
	HRESULT SaveAsBinary(HANDLE hFile, DWORD& dwByte);
	HRESULT LoadAsBinary(HANDLE hFile, DWORD& dwByte);
	void Set_Dead();

private:
	CModel*			m_pModelCom = { nullptr };
	CShader*		m_pShaderCom = { nullptr };
	MARKER_DESC		m_Desc = {};

	_float3		m_vScale = { };
	_float3		m_vTranslation = { };
	_float3		m_vDegrees = { };

	_int		m_iUnitCode = { 0 };
	_int		m_iUnitDescribe = { 0 };

	_char		m_szActiveEventName[_MAX_PATH] = {};


private:
	void ApplyChange_NotIndex();
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Ready_Components(void* pArg);
	HRESULT Bind_ShaderResources() override;

public:
	static CMarker* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CMarker* Clone(void* pArg, class CGameObject* pOwner) override;
	virtual void Free() override;
	void Describe_Entity() override;
};

NS_END