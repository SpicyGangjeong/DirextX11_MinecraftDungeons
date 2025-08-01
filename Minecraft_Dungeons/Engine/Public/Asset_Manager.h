#pragma once
#include "Base.h"

NS_BEGIN(Engine)

class ENGINE_DLL CAsset_Manager final : public CBase
{
private:
	CAsset_Manager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CAsset_Manager() = default;

public:
	HRESULT Load_Texture(TEXTURE eType, const _tchar* pTextureFilePath, const _wstring& wstrTextureKey, _uint iNumTextures);
	vector<ID3D11ShaderResourceView*>* Find_Textures(const _wstring& wstrTextureKey);

public:
	HRESULT Load_Sound(SD_KIND eKind, const _tchar* wstrSoundFilePath, FMOD_MODE eSoundMode = FMOD_DEFAULT);

private:
	_uint					m_iNumTextures = { };

	unordered_map<_wstring, vector<ID3D11ShaderResourceView*>*> m_mapSRVs = {};
	ID3D11Device* m_pDevice = { nullptr };
	ID3D11DeviceContext* m_pContext = { nullptr };

private:
	HRESULT Initialize();

public:
	static CAsset_Manager* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void Free() override;

};

NS_END