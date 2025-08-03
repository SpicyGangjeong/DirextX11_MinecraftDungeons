#include "pch.h"
#include "Asset_Manager.h"
#include "Sound_Manager.h"

CAsset_Manager::CAsset_Manager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : m_pDevice(pDevice),
    m_pContext(pContext)
{
    SAFE_ADDREF(pDevice);
    SAFE_ADDREF(pContext);
}

HRESULT CAsset_Manager::Load_Texture(TEXTURE eType, const _tchar* pTextureFilePath, const _wstring& wstrTextureKey, _uint iNumTextures)
{
    if (nullptr != Find_Textures(wstrTextureKey)) {
        return S_OK;
    }

    m_iNumTextures = iNumTextures;

    vector<ID3D11ShaderResourceView*>* m_pViews = new vector<ID3D11ShaderResourceView*>();
    m_pViews->reserve(iNumTextures);

    _tchar			szEXT[MAX_PATH] = {};

    _wsplitpath_s(pTextureFilePath, nullptr, 0, nullptr, 0, nullptr, 0, szEXT, MAX_PATH);

    _tchar			szFullPath[MAX_PATH] = {};

    for (size_t i = 0; i < iNumTextures; i++)
    {
        ID3D11ShaderResourceView*		pSRV = { nullptr };

        HRESULT			hr = { };

        wsprintf(szFullPath, pTextureFilePath, i);

        if (false == lstrcmp(szEXT, TEXT(".dds"))) {
            hr = CreateDDSTextureFromFile(m_pDevice, szFullPath, nullptr, &pSRV);
        }
        else if (false == lstrcmp(szEXT, TEXT(".tga"))){
            hr = E_FAIL;
        }
        else {
            hr = CreateWICTextureFromFile(m_pDevice, szFullPath, nullptr, &pSRV);
        }

        if (FAILED(hr)) {
            return E_FAIL;
        }

        m_pViews->push_back(pSRV);
    }
    m_mapSRVs.emplace(wstrTextureKey, m_pViews);

    return S_OK;
}

vector<ID3D11ShaderResourceView*>* CAsset_Manager::Find_Textures(const _wstring& wstrTextureKey)
{
    unordered_map<_wstring, vector<ID3D11ShaderResourceView*>*>::iterator iter = m_mapSRVs.find(wstrTextureKey);
    if (iter == m_mapSRVs.end()) {
        return nullptr;
    }
    return (*iter).second;
}

HRESULT CAsset_Manager::Load_Effects(const _tchar* pShaderFilePath, const _wstring& wstrEffectKey, const D3D11_INPUT_ELEMENT_DESC* pElements, _uint iNumElements)
{
    ID3DX11Effect* pEffect = Find_Effects(wstrEffectKey);
    if (nullptr != pEffect) {
        return E_FAIL;
    }

    UINT HLSLFlags = 0;
#ifdef _DEBUG
    HLSLFlags |= D3DCOMPILE_DEBUG;
#endif
    ID3DBlob* pErrorBlob = { nullptr };
    if (FAILED(D3DX11CompileEffectFromFile(pShaderFilePath, 
        nullptr, nullptr, HLSLFlags, 
        0, m_pDevice, &pEffect, &pErrorBlob))) {

        if (pErrorBlob) {
            OutputDebugStringA((char*)pErrorBlob->GetBufferPointer());
            pErrorBlob->Release();
        }

        return E_FAIL;
    }

    m_mapEffects.emplace(wstrEffectKey, pEffect);

    return S_OK;
}

ID3DX11Effect* CAsset_Manager::Find_Effects(const _wstring& wstrEffectKey)
{
    unordered_map<_wstring, ID3DX11Effect*>::iterator iter = m_mapEffects.find(wstrEffectKey);
    if (iter == m_mapEffects.end()) {
        return nullptr;
    }
    return (*iter).second;
}

HRESULT CAsset_Manager::Load_Sound(SD_KIND eKind, const _tchar* wstrSoundFilePath, FMOD_MODE eSoundMode)
{
    //// 사운드 생성, 파일 불러오기
    FMOD_RESULT fr = CSound_Manager::s_pSystem->createSound(
        CMyTools::ToString(wstrSoundFilePath).c_str(), // 대상 경로
        eSoundMode, // 재생 모드
        0,          // 인덱스?
        &CSound_Manager::s_ArrSounds[ENUM_CLASS(eKind)]);   // 대상 사운드
    if (fr == 0) {
        return S_OK;
    }
    return E_FAIL;
}

HRESULT CAsset_Manager::Initialize()
{
	return S_OK;
}

CAsset_Manager* CAsset_Manager::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
{
    CAsset_Manager* pInstance = new CAsset_Manager(pDevice, pContext);
    if (FAILED(pInstance->Initialize())) {
        SAFE_RELEASE(pInstance);
    }
    return pInstance;
}

void CAsset_Manager::Free()
{
	__super::Free();

    {
        unordered_map<_wstring, vector<ID3D11ShaderResourceView*>*>::iterator iter = m_mapSRVs.begin();
        for (; iter != m_mapSRVs.end();) {
            vector<ID3D11ShaderResourceView*>* pTextures = (*iter).second;
            vector<ID3D11ShaderResourceView*>::iterator vecIter = pTextures->begin();
            for (; vecIter != pTextures->end();) {
                SAFE_RELEASE((*vecIter));
                vecIter = pTextures->erase(vecIter);
            }
            pTextures->clear();
            Safe_Delete(pTextures);
            iter = m_mapSRVs.erase(iter);
        }
        m_mapSRVs.clear();
    }
    {
        unordered_map<_wstring, ID3DX11Effect*>::iterator iter = m_mapEffects.begin();
        for (; iter != m_mapEffects.end();) {
            SAFE_RELEASE((*iter).second);
            iter = m_mapEffects.erase(iter);
        }
        m_mapEffects.clear();
    }


    SAFE_RELEASE(m_pDevice);
    SAFE_RELEASE(m_pContext);
}
