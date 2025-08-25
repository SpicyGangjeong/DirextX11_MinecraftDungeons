#include "pch.h"
#include "Asset_Manager.h"
#include "Sound_Manager.h"
#include "Model.h"
#include "Mesh.h"
#include "Material.h"
#include "Bone.h"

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

    pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*>* pShaderInfo = Find_Effects(wstrEffectKey);
    if (nullptr != pShaderInfo) {
        return E_FAIL;
    }
    ID3DX11Effect* pEffect = { nullptr };
    UINT HLSLFlags = 0;

#ifdef _DEBUG
    HLSLFlags = D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#else
    HLSLFlags = D3DCOMPILE_OPTIMIZATION_LEVEL1;
#endif

    ID3DBlob* pErrorBlob = { nullptr };
    if (FAILED(D3DX11CompileEffectFromFile(pShaderFilePath, 
        nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, HLSLFlags,
        0, m_pDevice, &pEffect, &pErrorBlob))) {

        if (pErrorBlob) {
            OutputDebugStringA((char*)pErrorBlob->GetBufferPointer());
            pErrorBlob->Release();
        }

        return E_FAIL;
    }

    ID3DX11EffectTechnique* pTechnique = pEffect->GetTechniqueByIndex(0);
    if (nullptr == pTechnique) {
        return E_FAIL;
    }

    D3DX11_TECHNIQUE_DESC TechniqueDesc = {};
    if (FAILED(pTechnique->GetDesc(&TechniqueDesc))) {
        return E_FAIL;
    }

    _uint iNumPasses = TechniqueDesc.Passes;
    vector<ID3D11InputLayout*>* pLayouts = new vector<ID3D11InputLayout*>();
    for (_uint i = 0; i < iNumPasses; ++i) {
        ID3D11InputLayout* pInputLayout = { nullptr };
        ID3DX11EffectPass* pPass = pTechnique->GetPassByIndex(i);
        if (nullptr == pPass) {
            return E_FAIL;
        }
        D3DX11_PASS_DESC PassDesc = {};
        if (FAILED(pPass->GetDesc(&PassDesc))) {
            return E_FAIL;
        }
        if (FAILED(m_pDevice->CreateInputLayout(
            pElements, iNumElements,
            PassDesc.pIAInputSignature, PassDesc.IAInputSignatureSize,
            &pInputLayout
        ))) {
            return E_FAIL;
        }
        pLayouts->push_back(pInputLayout);
    }

    pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*> Result = { pEffect, pLayouts };
    m_mapEffects.emplace(wstrEffectKey, Result);

    return S_OK;
}


pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*>* CAsset_Manager::Find_Effects(const _wstring& wstrEffectKey)
{
    unordered_map<_wstring, pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*>>::iterator iter = m_mapEffects.find(wstrEffectKey);
    if (iter == m_mapEffects.end()) {
        return nullptr;
    }
    return &(*iter).second;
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

HRESULT CAsset_Manager::Load_Model_Desc(const _char* pModelFilePath, const _wstring& wstrModelKey, MODEL eType)
{
    MODEL_DESC* pDesc = Find_Model_Desc(wstrModelKey);
    if (pDesc != nullptr) {
        return E_FAIL;
    }
    pDesc = new MODEL_DESC;

    _char		szTextureFilePath[MAX_PATH] = {};
    char		szDrive[MAX_PATH] = {};
    char		szDir[MAX_PATH] = {};
    char		szFileName[MAX_PATH] = {};
    _splitpath_s(pModelFilePath, szDrive, MAX_PATH, szDir, MAX_PATH, szFileName, MAX_PATH, nullptr, 0);


    strcpy_s(szTextureFilePath, szDrive);
    strcat_s(szTextureFilePath, szDir);
    strcat_s(szTextureFilePath, szFileName);
    strcat_s(szTextureFilePath, ".bin");

    _wstring wstrPath = CMyTools::ToWstring(string(szTextureFilePath));
    HANDLE	hFile = CreateFile(wstrPath.c_str(),
        GENERIC_READ, NULL,
        NULL, OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL, NULL
    );

    if (hFile == INVALID_HANDLE_VALUE)
    {
        return E_FAIL;
    }

    DWORD	dwByte(0);
    _uint iNumMesh = {};
    _uint iNumMaterial = {};
    _uint iNumBone = {};
    if (!ReadFile(hFile, &iNumMesh, sizeof(_uint), &dwByte, nullptr))
    {
        return E_FAIL;
    }
    if (!ReadFile(hFile, &iNumMaterial, sizeof(_uint), &dwByte, nullptr))
    {
        return E_FAIL;
    }
    if (!ReadFile(hFile, &iNumBone, sizeof(_uint), &dwByte, nullptr))
    {
        return E_FAIL;
    }
    pDesc->pMeshes = new vector<CMesh*>; pDesc->pMeshes->reserve(iNumMesh);
    pDesc->pMaterials = new vector<CMaterial*>; pDesc->pMaterials->reserve(iNumMaterial);
    pDesc->pBones = new vector<CBone*>; pDesc->pBones->reserve(iNumMaterial);
    if (!ReadFile(hFile, &pDesc->eType, sizeof(MODEL), &dwByte, nullptr)) {
        return E_FAIL;
    }
    if (!ReadFile(hFile, &pDesc->PreTransformMatrix, sizeof(_float4x4), &dwByte, nullptr)) {
        return E_FAIL;
    }
    for (_uint i = 0; i < iNumMesh; ++i) {
        CMesh* pMesh = CMesh::Create(m_pDevice, m_pContext, hFile, dwByte);
        if (dwByte == 0 || pMesh == nullptr) {
            assert(false);
        }
        pDesc->pMeshes->push_back(pMesh);
    }
    for (_uint i = 0; i < iNumMaterial; ++i) {
        CMaterial* pMaterial = CMaterial::Create(m_pDevice, m_pContext, pModelFilePath, hFile, dwByte);
        if (dwByte == 0 || pMaterial == nullptr) {
            assert(false);
        }
        pDesc->pMaterials->push_back(pMaterial);
    }
    for (_uint i = 0; i < iNumBone; ++i) {
        CBone* pBone = CBone::Create(hFile, dwByte);
        if (dwByte == 0 || pBone == nullptr) {
            assert(false);
        }
        pDesc->pBones->push_back(pBone);
    }

    CloseHandle(hFile);

    m_mapModelDescription.emplace(wstrModelKey, pDesc);
    return S_OK;
}

MODEL_DESC* CAsset_Manager::Find_Model_Desc(const _wstring& wstrModelKey)
{
    unordered_map<_wstring, MODEL_DESC*>::iterator iter = m_mapModelDescription.find(wstrModelKey);
    if (m_mapModelDescription.end() == iter) {
        return nullptr;
    }
    return (*iter).second;
}

HRESULT CAsset_Manager::Load_Model_Desc(const _wstring& wstrModelKey, MODEL_DESC* pDesc)
{
    MODEL_DESC* pSearchDesc = Find_Model_Desc(wstrModelKey);
    if (pSearchDesc != nullptr) {
        return E_FAIL;
    }
    m_mapModelDescription.emplace(wstrModelKey, pDesc);
    return S_OK;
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

    { // Release SRV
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
    { // Release ShaderInfo
        unordered_map<_wstring, pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*>>::iterator iter = m_mapEffects.begin();
        for (; iter != m_mapEffects.end();) {
            pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*> pairShaderInfo = (*iter).second;
            vector<ID3D11InputLayout*>::iterator vecIter = pairShaderInfo.second->begin();
            for (; vecIter != pairShaderInfo.second->end();) {
                SAFE_RELEASE((*vecIter));
                vecIter = pairShaderInfo.second->erase(vecIter);
            }
            pairShaderInfo.second->clear();
            SAFE_RELEASE(pairShaderInfo.first);
            if (pairShaderInfo.second->size() > 0) {
                assert(false);
            }
            Safe_Delete(pairShaderInfo.second);
            iter = m_mapEffects.erase(iter);
        }
        m_mapEffects.clear();
    }
    { // Release Models
        unordered_map<_wstring, MODEL_DESC*>::iterator outIter = m_mapModelDescription.begin();
        for (; outIter != m_mapModelDescription.end();) {
            { // Meshes
                vector<CMesh*>* pMeshes = (*outIter).second->pMeshes;
                vector<CMesh*>::iterator vecIter = pMeshes->begin();
                for (; vecIter != pMeshes->end();) {
                    SAFE_RELEASE((*vecIter));
                    vecIter = pMeshes->erase(vecIter);
                }
                pMeshes->clear();
                Safe_Delete(pMeshes);
            }
            { // Materials
                vector<CMaterial*>* pMaterials = (*outIter).second->pMaterials;
                vector<CMaterial*>::iterator vecIter = pMaterials->begin();
                for (; vecIter != pMaterials->end();) {
                    SAFE_RELEASE((*vecIter));
                    vecIter = pMaterials->erase(vecIter);
                }
                pMaterials->clear();
                Safe_Delete(pMaterials);
            }
            { // Bone
                vector<CBone*>* pBones = (*outIter).second->pBones;
                vector<CBone*>::iterator vecIter= pBones->begin();
                for (; vecIter != pBones->end();) {
                    SAFE_RELEASE((*vecIter));
                    vecIter = pBones->erase(vecIter);
                }
                pBones->clear();
                Safe_Delete(pBones);
            }
            (*outIter).second->pMeshes = {};
            (*outIter).second->pMaterials = {};
            (*outIter).second->pBones = {};
            Safe_Delete((*outIter).second);
            outIter = m_mapModelDescription.erase(outIter);
        }
        m_mapModelDescription.clear();
    }

    SAFE_RELEASE(m_pDevice);
    SAFE_RELEASE(m_pContext);
}
