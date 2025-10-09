#pragma once
#include "Editor_Define.h"
#include "GameObject.h"

NS_BEGIN(Editor)

class CEffectObject final : public CGameObject
{
private:
	typedef struct tagEffectInitializeDesc {
		_int		iCurrentShaderPass = { 4 };
		_float4x4	matInitialTransform = { };
		_float		fMaximumTime = { 1.f };
		_float		fAccumulatedTime = { 0.f };
		_float		fDeltaU = { 0.f };
		_float		fDeltaV = { 0.f };
		_float3		vDeltaScale = { 0.f, 0.f, 0.f };
		_float3		vDeltaTranslation = { 0.f, 0.f, 0.f };
		_float3		vDeltaRotation = { 0.f, 0.f, 0.f };
		_bool		bRepeat = { true };
	}EFFECT_INITIALIZE_DESC;
	typedef struct tagEffectResourcesPaths {
		_char	szMeshPath[MAX_PATH] = {};
		_char	szDiffuseTexturePath[MAX_PATH] = {};
		_char	szMaskingTexturePath[MAX_PATH] = {};
	}EFFECT_RESOURCES_PATHS;
protected:
	CEffectObject(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectObject(const CEffectObject& rhs);
	virtual ~CEffectObject() = default;

public:
	virtual void Priority_Update(_float fTimeDelta) override;
	virtual void Update(_float fTimeDelta) override;
	virtual void Late_Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

	HRESULT SaveAsBinary(HANDLE hFile, DWORD& dwByte);
	HRESULT LoadAsBinary(HANDLE hFile, DWORD& dwByte);

	_int* Get_ShaderPassIndex();
	void Set_MeshPath(const _char* const szMeshPath, CMesh* pMesh);
	void Set_DiffuseTexturePath(const _char* const szTexturePath, ID3D11ShaderResourceView* pDiffuseSRV);
	void Set_MaskingTexturePath(const _char* const szTexturePath, ID3D11ShaderResourceView* pMaskingSRV);

protected:
	ID3D11ShaderResourceView*		m_pDiffuseSRV			= { nullptr };
	ID3D11ShaderResourceView*		m_pMaskingSRV			= { nullptr };
	CShader*						m_pShaderCom			= { nullptr };
	CMesh*							m_pMesh					= { nullptr };
	
	EFFECT_INITIALIZE_DESC m_Desc = {};
	EFFECT_RESOURCES_PATHS m_Paths = {};
	_float3		m_vScale = { 1.f, 1.f, 1.f };
	_float3		m_vTranslation = { };
	_float3		m_vDegrees = { };

protected:
	virtual HRESULT Initialize_Prototype() override;
	virtual HRESULT Initialize(void* pArg) override;
	HRESULT Bind_ShaderResources() override;
	HRESULT Ready_Components(void* pArg);
	void RepeatEffect();
	void ApplyDelta(_float fDeltaTime);

public:
	static CEffectObject* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CEffectObject* Clone(void* pArg, CGameObject* pOwner);
	virtual void Free();

	// CGameObject을(를) 통해 상속됨
	void Describe_Entity() override;
};

NS_END