#pragma once
#include "Base.h"

NS_BEGIN(Engine)

class ENGINE_DLL CAsset_Manager final : public CBase
{
private:
	CAsset_Manager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CAsset_Manager() = default;

public: // TEXTURE
	HRESULT Load_Texture(TEXTURE eType, const _tchar* pTextureFilePath, const _wstring& wstrTextureKey, _uint iNumTextures);
	vector<ID3D11ShaderResourceView*>* Find_Textures(const _wstring& wstrTextureKey);

public: // EFFECTS
	HRESULT Load_Effects(const _tchar* pShaderFilePath, const _wstring& wstrEffectKey, const D3D11_INPUT_ELEMENT_DESC* pElements, _uint iNumElements);
	pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*>* Find_Effects(const _wstring& wstrEffectKey);

public: // SOUNDS
	HRESULT Load_Sound(SD_KIND eKind, const _tchar* wstrSoundFilePath, FMOD_MODE eSoundMode = FMOD_DEFAULT);

public: // MODEL_DESC
	HRESULT Load_Model_Desc(const _char* pModelFilePath, const _wstring& wstrModelKey, MODEL eType);
	struct MODEL_DESC* Find_Model_Desc(const _wstring& wstrModelKey);
	
#ifdef ASSIMP_IMPORT
	HRESULT Load_Model_Desc(const _wstring& wstrModelKey, struct MODEL_DESC* pDesc);
#endif // ASSIMP_IMPORT



private:
	_uint					m_iNumTextures = { };

	unordered_map<_wstring, vector<ID3D11ShaderResourceView*>*>					m_mapSRVs = {};
	unordered_map<_wstring, struct MODEL_DESC*>									m_mapModelDescription= {};
	unordered_map<_wstring, pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*>>	m_mapEffects = {};


	ID3D11Device* m_pDevice = { nullptr };
	ID3D11DeviceContext* m_pContext = { nullptr };

private:
	HRESULT Initialize();

public:
	static CAsset_Manager* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void Free() override;

};

NS_END