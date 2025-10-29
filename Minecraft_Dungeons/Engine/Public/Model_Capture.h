#pragma once
#include "Component.h"

NS_BEGIN(Engine)

class ENGINE_DLL CModel_Capture final : public CComponent
{
public:
	typedef struct tagCaptureInfo
	{
		_float4x4*	pCaptureMatrices = { nullptr };
		_float4x4	matWorld = {};
		_float		fCaptureLifeTime = {};
	}CAPTUREINFO, *LPCAPTUREINFO;

	typedef struct tagModelCapturedDesc
	{
		vector<class CMesh*>* pMeshes = { nullptr };
		_float fMaxCaptureLifeTime = {};
		_uint iShaderPass = {};
		_uint iMaximumCapture = { 10 };
		_uint iNumBones = {};
	}MODELCAPTURE_DESC;
private:
	CModel_Capture(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	CModel_Capture(const CModel_Capture& rhs);
	virtual ~CModel_Capture() = default;

public:
	HRESULT Update_Capture(_float fDeltaTime);
	HRESULT Render(class CShader* pShader);
	HRESULT Capture_Model(class CModel* pModel, const _float4x4& TransformMatrix);

private:
	vector<class CMesh*>	m_Meshes;
	list<CAPTUREINFO*>		m_CaptureInfos = { };
	queue<CAPTUREINFO*>		m_RemainingInfos = { };
	_float					m_fMaxCaptureLifeTime = {};
	_uint					m_iShaderPass = {};
	_uint					m_iMaximumCapture = { 10 };
	_uint					m_iNumBones = { 0 };
private:
	HRESULT Initialize_Prototype() override;
	HRESULT Initialize(void* pArg) override;
	
public:
	static CModel_Capture* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual CModel_Capture* Clone(void* pArg, class CGameObject* pOwner = nullptr) override;
	virtual void Free() override;


	// CComponent을(를) 통해 상속됨
	void Describe_Entity() override;

};

NS_END