#pragma once
#include "Base.h"

NS_BEGIN(Engine)

class ENGINE_DLL CAsset_Manager final : public CBase
{
	// 게임 표면상의 에셋(외부 모델, 데이터파일, 파싱, 바이너리파일 등)을 위한 매니저
	// 각종 임시 상태를 담아두는 저장소, 게임의 클래스의 변형을 주기 위한 에셋들
private:
	CAsset_Manager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual ~CAsset_Manager() = default;

public: // Extra
	HRESULT Load_FileNames(const _wstring& wstrFolderKey, const _char* pFolderPath);
	vector<_string>* Find_FileNames(const _wstring& wstrFolderKey);
	_int Get_FileNamesIndex(const _wstring& wstrFolderKey, const _char* pFileName);

public: // Fonts
	HRESULT Load_Font(const _tchar* pFontFilePath, const _wstring& wstrFontKey);
	HRESULT Render_Font(const _wstring& strFontKey, const _tchar* pText, const _float2& vPosition, _fvector vColor);

public: // Cells
	HRESULT Load_Cells(const _tchar* pNavigationDataFiles, const _wstring& wstrTextureKey);
	vector<class CCell*>* Find_Cells(const _wstring& wstrTextureKey);

public: // TEXTURE
	HRESULT Load_SRV(const _char* szPath, ID3D11ShaderResourceView** ppSRV);
	HRESULT Load_Texture(TEXTURE eType, const _tchar* pTextureFilePath, const _wstring& wstrTextureKey, _uint iNumTextures);
	vector<ID3D11ShaderResourceView*>* Find_Textures(const _wstring& wstrTextureKey);

public: // SHADER_EFFECTS
	HRESULT Load_Shader_Effects(const _tchar* pShaderFilePath, const _wstring& wstrEffectKey, const D3D11_INPUT_ELEMENT_DESC* pElements, _uint iNumElements);
	pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*>* Find_Shader_Effects(const _wstring& wstrEffectKey);

public: // SOUNDS
	HRESULT Load_Sound(SOUND::SD_KIND eKind, const _tchar* wstrSoundFilePath, FMOD_MODE eSoundMode = FMOD_DEFAULT);

public: // MODEL_DESC
	HRESULT Load_Model_Desc(const _char* pModelFilePath, const _wstring& wstrModelKey);
	MODEL_DESC* Find_Model_Desc(const _wstring& wstrModelKey);

#ifdef EDITOR_PROJECT
	HRESULT Load_Model_Desc(const _wstring& wstrModelKey, MODEL_DESC* pDesc); // 강제삽입
#endif // EDITOR_PROJECT

public: //EFFECTS
	HRESULT Load_GamePlay_Effect(const _char* pEffectFilePath, const _wstring& wstrEffectKey);
	EFFECT_DESC* Find_GamePlay_Effect(const _wstring& wstrEffectKey);

public: // PARTICLES
	HRESULT Load_Particle(const _char* pParticleFilePath, const _wstring& wstrParticleKey);
	PARTICLE_DESC* Find_Particle(const _wstring& wstrParticleKey);

private:
	unordered_map<_wstring, class CCustomFont*>									m_mapFonts = {};
	unordered_map<_wstring, vector<_string>>									m_mapFolderContentsNames = {};

	unordered_map<_wstring, vector<class CCell*>*>								m_mapCells = {};

	unordered_map<_wstring, vector<ID3D11ShaderResourceView*>*>					m_mapSRVs = {};
	unordered_map<_wstring, MODEL_DESC*>										m_mapModelDescription = {};
	unordered_map<_wstring, EFFECT_DESC*>										m_mapGamePlayEffectDescription = {};
	unordered_map<_wstring, PARTICLE_DESC*>										m_mapParticleDescription = {};
	unordered_map<_wstring, pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*>>	m_mapShaderEffects = {};

	ID3D11Device* m_pDevice = { nullptr };
	ID3D11DeviceContext* m_pContext = { nullptr };

private:
	HRESULT ParseTextureStreamToSRVs(_uint iNumTextures, const _tchar* pTextureFilePath, vector<ID3D11ShaderResourceView*>& Views);
	HRESULT ParseTexturePathToSRVs(const _tchar* pTextureFolderPath, vector<ID3D11ShaderResourceView*>& Views);

	class CCustomFont* Find_Font(const _wstring& strFontKey);
	HRESULT Initialize();


public:
	static CAsset_Manager* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
	virtual void Free() override;

};

NS_END