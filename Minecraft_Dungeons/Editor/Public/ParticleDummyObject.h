#pragma once
#include "Editor_Define.h"
#include "GameObject.h"

NS_BEGIN(Editor)

class CParticleDummyObject final : public CGameObject
{
protected:
	CParticleDummyObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CParticleDummyObject(const CParticleDummyObject& rhs);
	virtual ~CParticleDummyObject() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

	HRESULT SaveAsBinary(HANDLE hFile, DWORD& dwByte) const;
	HRESULT LoadAsBinary(HANDLE hFile, DWORD& dwByte);
	HRESULT Bind_Resources();
	HRESULT Render_Instance();

	void Drop(_float fTimeDelta);
	void Spread(_float fTimeDelta);
	void Throw(_float fTimeDelta);

	_int* Get_ShaderPassIndex();
	void Set_DiffuseTexturePath(const _char* const szTexturePath, ID3D11ShaderResourceView* pDiffuseSRV);
	void Set_MaskingTexturePath(const _char* const szTexturePath, ID3D11ShaderResourceView* pMaskingSRV);
	void Set_DisolvingTexturePath(const _char* const szTexturePath, ID3D11ShaderResourceView* pDisolvingSRV);

	const _char* const m_szFuncs[PARTICLE_FUNC_VARIATION] = {
		/*00*/ "Drop",
		/*01*/ "Spread",
		/*02*/ "Throw",
	};

protected:
	CShader* m_pShaderCom = { nullptr };
	PARTICLE_INFO_DESC m_Info = {};
	PARTICLE_RESOURCES_PATHS m_Paths = {};

	ID3D11ShaderResourceView* m_pDiffuseSRV = { nullptr };
	ID3D11ShaderResourceView* m_pMaskingSRV = { nullptr };
	ID3D11ShaderResourceView* m_pDisolvingSRV = { nullptr };

	_int m_iSelectedDiffuseTextureIndex = { 0 };
	_int m_iSelectedMaskingTextureIndex = { 0 };
	_int m_iSelectedDisolveTextureIndex = { 0 };


protected:
	_int		m_iNumInstance = {};
	_float2		m_vSize = {};
	_float3		m_vCenter = {};
	_float3		m_vRange = {};
	_float3		m_vPivot = {};
	_float2		m_vLifeTime = {};
	_float2		m_vSpeed = {};
	_bool		m_bIsLoop = {};


	_float2		m_vDeltaUV = { 1.f, 1.f };

	_uint* m_pIndexU = { nullptr };
	_uint* m_pIndexV = { nullptr };

protected:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Bind_ShaderResources() override;
	HRESULT Ready_Components(void* pArg);
	void Initialize_VIBuffer();
	void Initialize_DummyInfo();

public:
	static CParticleDummyObject* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CParticleDummyObject* Clone(void* pArg, CGameObject* pOwner);
	virtual void Free();

	// CGameObject을(를) 통해 상속됨
	void Describe_Entity() override;
};

NS_END