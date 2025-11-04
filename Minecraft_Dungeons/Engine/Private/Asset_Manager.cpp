#include "pch.h"
#include "Asset_Manager.h"
#include "Sound_Manager.h"
#include "Model.h"
#include "Mesh.h"
#include "Material.h"
#include "Bone.h"
#include "Animation.h"
#include "Cell.h"
#include "CustomFont.h"

CAsset_Manager::CAsset_Manager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : m_pDevice(pDevice),
    m_pContext(pContext)
{
    SAFE_ADDREF(pDevice);
    SAFE_ADDREF(pContext);
}

HRESULT CAsset_Manager::Load_FileNames(const _wstring& wstrFolderKey, const _char* pFolderPath)
{
    vector<_string>* pExistingNames = Find_FileNames(wstrFolderKey);
    if (nullptr != pExistingNames) {
        return E_FAIL;
    }

    vector<_string> FileContentsNames = {};
    {
        _string strFolder = pFolderPath;
        _string strSearch = strFolder + "\\*";
        {
            WIN32_FIND_DATAA fileData{};
            HANDLE hFindResult = FindFirstFileA(strSearch.c_str(), &fileData);
            if (hFindResult == INVALID_HANDLE_VALUE) {
                return E_FAIL;
            }
            FileContentsNames.reserve(128);
            do {
                if (fileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                    continue; // ..폴더 무시
                }
                _string strName = fileData.cFileName;
                _string strFull = strFolder + "\\" + strName;

                FileContentsNames.push_back(fileData.cFileName);
            } while (FindNextFileA(hFindResult, &fileData));
            FindClose(hFindResult);
            sort(FileContentsNames.begin(), FileContentsNames.end());
            if (FileContentsNames.empty()) {
                return E_FAIL;
            }
        }
    }
    FileContentsNames.shrink_to_fit();
    m_mapFolderContentsNames.emplace(wstrFolderKey, FileContentsNames);
    return S_OK;
}
vector<_string>* CAsset_Manager::Find_FileNames(const _wstring& wstrFolderKey)
{
    unordered_map<_wstring, vector<_string>>::iterator iter = m_mapFolderContentsNames.find(wstrFolderKey);
    if (iter == m_mapFolderContentsNames.end()) {
        return nullptr;
    }
    return &(*iter).second;
}
_int CAsset_Manager::Get_FileNamesIndex(const _wstring& wstrFolderKey, const _char* pFileName)
{
    _int iResult = -1;
    vector<_string>* pExistingNames = Find_FileNames(wstrFolderKey);
    if (nullptr == pExistingNames) {
        return iResult;
    }
    auto iter = find_if(pExistingNames->begin(), pExistingNames->end(), [pFileName, &iResult](const _string& str) { iResult += 1; return str == pFileName; });
    if (iter == pExistingNames->end()) {
        return iResult = -1;
    }
    return iResult;
}
HRESULT CAsset_Manager::Load_Font(const _tchar* pFontFilePath, const _wstring& wstrFontKey)
{
    if (nullptr != Find_Font(wstrFontKey)) {
        return E_UNEXPECTED;
    }
    CCustomFont* pFont = CCustomFont::Create(m_pDevice, m_pContext, pFontFilePath);
    if (nullptr == pFont) {
        return E_FAIL;
    }
    m_mapFonts.emplace(wstrFontKey, pFont);
    
    return S_OK;
}

HRESULT CAsset_Manager::Render_Font(const _wstring& wstrFontKey, const _tchar* pText, const _float2& vPosition, _fvector vColor)
{
    CCustomFont* pFont = Find_Font(wstrFontKey);
    if (nullptr == pFont) {
        return E_UNEXPECTED;
    }

    return pFont->Render_Font(pText, vPosition, vColor);
}

HRESULT CAsset_Manager::Load_Cells(const _tchar* pNavigationDataFiles, const _wstring& wstrTextureKey)
{
    if (nullptr != Find_Cells(wstrTextureKey)) {
        return E_UNEXPECTED;
    }

    // Load_Cells
    vector<CCell*>* pCells = new vector<CCell*>;
    _ulong		dwByte = { };
    HANDLE		hFile = CreateFile(pNavigationDataFiles, 
        GENERIC_READ, 0, nullptr, 
        OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
    if (0 == hFile){
        return E_FAIL;
    }

    _uint iSize = {};
    if (!ReadFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr)) {
        return E_FAIL;
    }
    for (_uint i = 0; i < iSize; ++i)
    {
        CCell* pCell = CCell::Create(m_pDevice, m_pContext);
        if (nullptr == pCell) {
            return E_FAIL;
        }
        pCell->LoadAsBinary(hFile, dwByte, i);
        pCells->push_back(pCell);
    }
    CloseHandle(hFile);

    // SetUp_Neighbors
    for (auto& pSourCell : *pCells)
    {
        for (auto& pDestCell : *pCells)
        {
            if (pSourCell == pDestCell)
                continue;

            if (true == pDestCell->Compare(pSourCell->Get_Point(NAVI_POINT::A), pSourCell->Get_Point(NAVI_POINT::B)))
            {
                pSourCell->Set_Neighbor(NAVI_LINE::AB, pDestCell);
            }

            if (true == pDestCell->Compare(pSourCell->Get_Point(NAVI_POINT::B), pSourCell->Get_Point(NAVI_POINT::C)))
            {
                pSourCell->Set_Neighbor(NAVI_LINE::BC, pDestCell);
            }

            if (true == pDestCell->Compare(pSourCell->Get_Point(NAVI_POINT::C), pSourCell->Get_Point(NAVI_POINT::A)))
            {
                pSourCell->Set_Neighbor(NAVI_LINE::CA, pDestCell);
            }
        }
    }

    m_mapCells.emplace(wstrTextureKey, pCells);

    return S_OK;
}



vector<CCell*>* CAsset_Manager::Find_Cells(const _wstring& wstrTextureKey)
{
    unordered_map<_wstring, vector<CCell*>*>::iterator iter = m_mapCells.find(wstrTextureKey);
    if (iter == m_mapCells.end()) {
        return nullptr;
    }
    return (*iter).second;
}


HRESULT CAsset_Manager::Load_SRV(const _char* szPath, ID3D11ShaderResourceView** ppSRV)
{
    *ppSRV = nullptr;
    _char		szTextureFileName[MAX_PATH] = {};
    _char		szTextureFilePath[MAX_PATH] = {};
    _char		szDrive[MAX_PATH] = {};
    _char		szDir[MAX_PATH] = {};
    _char		szFileName[MAX_PATH] = {};
    _char		szEXT[MAX_PATH] = {};
    _splitpath_s(szPath, szDrive, MAX_PATH, szDir, MAX_PATH, szFileName, MAX_PATH, szEXT, MAX_PATH);
    strcpy_s(szTextureFileName, szDrive);
    strcat_s(szTextureFileName, szDir);
    strcat_s(szTextureFileName, szFileName);

    strcat_s(szTextureFilePath, szTextureFileName);
    strcat_s(szTextureFilePath, ".dds");

    HRESULT			hr = {};

    hr = CreateDDSTextureFromFile(m_pDevice, CMyTools::ToWstring(szTextureFilePath).c_str(), nullptr, ppSRV); // 일단 dds로 시도하고
    if (FAILED(hr)) {
        memset(szTextureFilePath, 0, sizeof(_char) * MAX_PATH); // 실패하면 원래 확장자로 다시 시도
        strcat_s(szTextureFilePath, szTextureFileName);
        strcat_s(szTextureFilePath, szEXT);

        if (false == strcmp(".tga", szEXT)) {
            assert(false); // trying to Load TGA
            hr = S_OK;
        }
        else {
            hr = CreateWICTextureFromFile(m_pDevice, CMyTools::ToWstring(szTextureFilePath).c_str(), nullptr, ppSRV);
        }
    }
    return hr;
}


HRESULT CAsset_Manager::Load_Texture(TEXTURE eType, const _tchar* pTextureFilePath, const _wstring& wstrTextureKey, _uint iNumTextures)
{
    if (nullptr != Find_Textures(wstrTextureKey)) {
        return E_UNEXPECTED;
    }
    vector<ID3D11ShaderResourceView*>* pViews = new vector<ID3D11ShaderResourceView*>();

    if (eType == TEXTURE::STREAM) {
        if (FAILED(ParseTextureStreamToSRVs(iNumTextures, pTextureFilePath, *pViews))){
            return E_FAIL;
        }
    }
    else if (eType == TEXTURE::PATH) {
        if (FAILED(ParseTexturePathToSRVs(pTextureFilePath, *pViews))) {
            return E_FAIL;
        }
    }

    m_mapSRVs.emplace(wstrTextureKey, pViews);

    return S_OK;
}

HRESULT CAsset_Manager::ParseTextureStreamToSRVs(_uint iNumTextures, const _tchar* pTextureFilePath, vector<ID3D11ShaderResourceView*>& Views)
{
    Views.reserve(iNumTextures);

    _tchar			szFullPath[MAX_PATH] = {};

    ID3D11ShaderResourceView* pSRV = { nullptr };

    HRESULT			hr = {};

    for (size_t i = 0; i < iNumTextures; i++)
    {
        wsprintf(szFullPath, pTextureFilePath, i);

        hr = Load_SRV(CMyTools::ToString(szFullPath).c_str(), &pSRV);

        if (FAILED(hr)) {
            return E_FAIL;
        }

        Views.push_back(pSRV);
    }
    return S_OK;
}

HRESULT CAsset_Manager::ParseTexturePathToSRVs(const _tchar* pTextureFolderPath, vector<ID3D11ShaderResourceView*>& Views)
{
    _wstring wstrFolder = pTextureFolderPath;
    _wstring wstrSearch = wstrFolder + L"\\*";
    vector<_wstring> files;
    {
        WIN32_FIND_DATAW fileData{};
        HANDLE hFindResult = FindFirstFileW(wstrSearch.c_str(), &fileData);
        if (hFindResult == INVALID_HANDLE_VALUE) {
            return E_FAIL;
        }
        files.reserve(128);
        do {
            if (fileData.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) {
                continue; // ..폴더 무시
            }
            _wstring wstrName = fileData.cFileName;
            _wstring wstrFull = wstrFolder + L"\\" + wstrName;

            files.push_back(wstrFull);
        } while (FindNextFileW(hFindResult, &fileData));
        FindClose(hFindResult);
        sort(files.begin(), files.end());
        if (files.empty()) {
            return E_FAIL;
        }
    }

    Views.reserve(files.size());
    ID3D11ShaderResourceView* pSRV = { nullptr };
    HRESULT hr;
    for (const auto& filePath : files)
    {
        hr = CreateDDSTextureFromFile(m_pDevice, filePath.c_str(), nullptr, &pSRV);
        if (FAILED(hr)) {
            hr = CreateWICTextureFromFile(m_pDevice, filePath.c_str(), nullptr, &pSRV);
        }

        if (FAILED(hr)) {
            return hr;
        }

        Views.push_back(pSRV);
    }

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

HRESULT CAsset_Manager::Load_Shader_Effects(const _tchar* pShaderFilePath, const _wstring& wstrEffectKey, const D3D11_INPUT_ELEMENT_DESC* pElements, _uint iNumElements)
{
    pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*>* pShaderInfo = Find_Shader_Effects(wstrEffectKey);
    if (nullptr != pShaderInfo) {
        return E_UNEXPECTED;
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
    m_mapShaderEffects.emplace(wstrEffectKey, Result);

    return S_OK;
}


pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*>* CAsset_Manager::Find_Shader_Effects(const _wstring& wstrEffectKey)
{
    unordered_map<_wstring, pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*>>::iterator iter = m_mapShaderEffects.find(wstrEffectKey);
    if (iter == m_mapShaderEffects.end()) {
        return nullptr;
    }
    return &(*iter).second;
}

HRESULT CAsset_Manager::Load_Sound(SOUND::SD_KIND eKind, const _tchar* wstrSoundFilePath, FMOD_MODE eSoundMode)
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

HRESULT CAsset_Manager::Load_Model_Desc(const _char* pModelFilePath, const _wstring& wstrModelKey)
{
    MODEL_DESC* pDesc = Find_Model_Desc(wstrModelKey);
    if (pDesc != nullptr) {
        return E_UNEXPECTED;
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
        CloseHandle(hFile);
        return E_FAIL;
    }

    DWORD	dwByte(0);
    _uint iNumBone = {};
    _uint iNumMesh = {};
    _uint iNumMaterial = {};
    _uint iNumAnimation = {};
    if (!ReadFile(hFile, &iNumBone, sizeof(_uint), &dwByte, nullptr))
    {
        return E_FAIL;
    }
    if (!ReadFile(hFile, &iNumMesh, sizeof(_uint), &dwByte, nullptr))
    {
        return E_FAIL;
    }
    if (!ReadFile(hFile, &iNumMaterial, sizeof(_uint), &dwByte, nullptr))
    {
        return E_FAIL;
    }
    if (!ReadFile(hFile, &iNumAnimation, sizeof(_uint), &dwByte, nullptr))
    {
        return E_FAIL;
    }
    pDesc->pMeshes = new vector<CMesh*>; pDesc->pMeshes->reserve(iNumMesh);
    pDesc->pMaterials = new vector<CMaterial*>; pDesc->pMaterials->reserve(iNumMaterial);
    pDesc->pBones = new vector<CBone*>; pDesc->pBones->reserve(iNumMaterial);
    pDesc->pAnimations = new vector<CAnimation*>; pDesc->pAnimations->reserve(iNumAnimation);
    if (!ReadFile(hFile, &pDesc->eType, sizeof(MODEL), &dwByte, nullptr)) {
        return E_FAIL;
    }
    if (!ReadFile(hFile, &pDesc->PreTransformMatrix, sizeof(_float4x4), &dwByte, nullptr)) {
        return E_FAIL;
    }
    if (!ReadFile(hFile, &pDesc->iRootBoneIndex, sizeof(_uint), &dwByte, nullptr)) {
        return E_FAIL;
    }
    for (_uint i = 0; i < iNumBone; ++i) {
        CBone* pBone = CBone::Create(hFile, dwByte);
        if (dwByte == 0 || pBone == nullptr) {
            assert(false);
        }
        pDesc->pBones->push_back(pBone);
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
    for (_uint i = 0; i < iNumAnimation; ++i) {
        CAnimation* pAnimation = CAnimation::Create(hFile, dwByte);
        if (dwByte == 0 || pAnimation == nullptr) {
            assert(false);
        }
        pDesc->pAnimations->push_back(pAnimation);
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

#ifdef EDITOR_PROJECT
HRESULT CAsset_Manager::Load_Model_Desc(const _wstring& wstrModelKey, MODEL_DESC* pDesc)
{
    MODEL_DESC* pSearchDesc = Find_Model_Desc(wstrModelKey);
    if (pSearchDesc != nullptr) {
        return E_UNEXPECTED;
    }
    m_mapModelDescription.emplace(wstrModelKey, pDesc);
    return S_OK;
}
HRESULT CAsset_Manager::Load_GamePlay_Effect(const _char* pEffectFilePath, const _wstring& wstrEffectKey)
{
    EFFECT_DESC* pDesc = Find_GamePlay_Effect(wstrEffectKey);
    if (nullptr != pDesc) {
        return E_UNEXPECTED;
    }
    pDesc = new EFFECT_DESC;
    EFFECT_RESOURCES_PATHS Paths = {};
    { // 파일 읽기
        HANDLE hFile = CreateFile(CMyTools::ToWstring(pEffectFilePath).c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
        if (0 == hFile) {
            return E_FAIL;
        }
        DWORD	dwByte = { 0 };
        if (!ReadFile(hFile, &pDesc->Info, sizeof(EFFECT_INFO_DESC), &dwByte, nullptr)) {
            return E_FAIL;
        }
        pDesc->Info.fAccumulatedTime = 0.f;
        if (!ReadFile(hFile, &Paths, sizeof(EFFECT_RESOURCES_PATHS), &dwByte, nullptr)) {
            return E_FAIL;
        }
        pDesc->Resources.pMesh = CMesh::Create(m_pDevice, m_pContext, hFile, dwByte);
        if (nullptr == pDesc->Resources.pMesh) {
            return E_FAIL;
        }
        CloseHandle(hFile);
    }
    Load_SRV(Paths.szDiffuseTexturePath, &pDesc->Resources.pDiffuseSRV);
    Load_SRV(Paths.szMaskingTexturePath, &pDesc->Resources.pMaskingSRV);

    m_mapGamePlayEffectDescription.emplace(wstrEffectKey, pDesc);

    return S_OK;
}
EFFECT_DESC* CAsset_Manager::Find_GamePlay_Effect(const _wstring& wstrEffectKey)
{
    unordered_map<_wstring, EFFECT_DESC*>::iterator iter = m_mapGamePlayEffectDescription.find(wstrEffectKey);
    if (iter == m_mapGamePlayEffectDescription.end()) {
        return nullptr;
    }
    return (*iter).second;
}
HRESULT CAsset_Manager::Load_Particle(const _char* pParticleFilePath, const _wstring& wstrParticleKey)
{
    PARTICLE_DESC* pDesc = Find_Particle(wstrParticleKey);
    if (nullptr != pDesc) {
        return E_UNEXPECTED;
    }
    pDesc = new PARTICLE_DESC();

    PARTICLE_RESOURCES_PATHS Paths = {};
    { // 파일 읽기
        HANDLE hFile = CreateFile(CMyTools::ToWstring(pParticleFilePath).c_str(), GENERIC_READ, 0, nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, 0);
        if (0 == hFile) {
            return E_FAIL;
        }
        DWORD	dwByte = { 0 };
        if (!ReadFile(hFile, &pDesc->Info, sizeof(PARTICLE_INFO_DESC), &dwByte, nullptr)) {
            return E_FAIL;
        }
        if (!ReadFile(hFile, &Paths, sizeof(PARTICLE_RESOURCES_PATHS), &dwByte, nullptr)) {
            return E_FAIL;
        }
        CloseHandle(hFile);
    }
    Load_SRV(Paths.szDiffuseTexturePath, &pDesc->Resources.pDiffuseSRV);
    Load_SRV(Paths.szMaskingTexturePath, &pDesc->Resources.pMaskingSRV);
    Load_SRV(Paths.szDisolvingTexturePath, &pDesc->Resources.pDisolveSRV);

    m_mapParticleDescription.emplace(wstrParticleKey, pDesc);
    
    return S_OK;
}
PARTICLE_DESC* CAsset_Manager::Find_Particle(const _wstring& wstrParticleKey)
{
    unordered_map<_wstring, PARTICLE_DESC*>::iterator iter = m_mapParticleDescription.find(wstrParticleKey);
    if (iter == m_mapParticleDescription.end()) {
        return nullptr;
    }
    return iter->second;
}
#endif
CCustomFont* CAsset_Manager::Find_Font(const _wstring& strFontKey)
{
    unordered_map<_wstring, CCustomFont*>::iterator iter = m_mapFonts.find(strFontKey);
    if (iter == m_mapFonts.end()) {
        return nullptr;
    }
    return iter->second;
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
    DWORD dwCount = 0;
    {// Release Fonts
        unordered_map<_wstring, CCustomFont*>::iterator iter = m_mapFonts.begin();
        for (; iter != m_mapFonts.end();) {
            dwCount = SAFE_RELEASE(iter->second);
            if (dwCount != 0) {
                assert(false);
            }
            iter = m_mapFonts.erase(iter);
        } m_mapFonts.clear();

    }
    {// Release Cells
        unordered_map<_wstring, vector<CCell*>*>::iterator iter = m_mapCells.begin();
        for (; iter != m_mapCells.end();) {
            vector<CCell*>* pCells = (*iter).second;
            vector<CCell*>::iterator vecIter = pCells->begin();
            for (; vecIter != pCells->end();) {
                dwCount = SAFE_RELEASE((*vecIter));
                if (dwCount != 0) {
                    assert(false);
                }
                vecIter = pCells->erase(vecIter);
            }
            pCells->clear();
            Safe_Delete(pCells);
            iter = m_mapCells.erase(iter);
        }
        m_mapCells.clear();
    }
    { // Release SRV
        unordered_map<_wstring, vector<ID3D11ShaderResourceView*>*>::iterator iter = m_mapSRVs.begin();
        for (; iter != m_mapSRVs.end();) {
            vector<ID3D11ShaderResourceView*>* pTextures = (*iter).second;
            vector<ID3D11ShaderResourceView*>::iterator vecIter = pTextures->begin();
            for (; vecIter != pTextures->end();) {
                dwCount = SAFE_RELEASE((*vecIter));
                //if (dwCount != 0) {
                //    assert(false);
                //}
                vecIter = pTextures->erase(vecIter);
            }
            pTextures->clear();
            Safe_Delete(pTextures);
            iter = m_mapSRVs.erase(iter);
        }
        m_mapSRVs.clear();
    }
    { // Release ShaderInfo
        unordered_map<_wstring, pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*>>::iterator iter = m_mapShaderEffects.begin();
        for (; iter != m_mapShaderEffects.end();) {
            pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*> pairShaderInfo = (*iter).second;
            vector<ID3D11InputLayout*>::iterator vecIter = pairShaderInfo.second->begin();
            for (; vecIter != pairShaderInfo.second->end();) {
                dwCount = SAFE_RELEASE((*vecIter));
                if (dwCount != 0) {
                    assert(false);
                }
                vecIter = pairShaderInfo.second->erase(vecIter);
            }
            pairShaderInfo.second->clear();
            dwCount = SAFE_RELEASE(pairShaderInfo.first);
            if (dwCount != 0) {
                assert(false);
            }
            if (pairShaderInfo.second->size() > 0) {
                assert(false);
            }
            Safe_Delete(pairShaderInfo.second);
            iter = m_mapShaderEffects.erase(iter);
        }
        m_mapShaderEffects.clear();
    }
    { // Release Models
        unordered_map<_wstring, MODEL_DESC*>::iterator outIter = m_mapModelDescription.begin();
        for (; outIter != m_mapModelDescription.end();) {
            { // Meshes
                vector<CMesh*>* pMeshes = (*outIter).second->pMeshes;
                vector<CMesh*>::iterator vecIter = pMeshes->begin();
                for (; vecIter != pMeshes->end();) {
                    dwCount = SAFE_RELEASE((*vecIter));
                    if (dwCount != 0) {
                        assert(false);
                    }
                    vecIter = pMeshes->erase(vecIter);
                }
                pMeshes->clear();
                Safe_Delete(pMeshes);
            }
            { // Materials
                vector<CMaterial*>* pMaterials = (*outIter).second->pMaterials;
                vector<CMaterial*>::iterator vecIter = pMaterials->begin();
                for (; vecIter != pMaterials->end();) {
                    dwCount = SAFE_RELEASE((*vecIter));
                    if (dwCount != 0) {
                        assert(false);
                    }
                    vecIter = pMaterials->erase(vecIter);
                }
                pMaterials->clear();
                Safe_Delete(pMaterials);
            }
            { // Bone
                vector<CBone*>* pBones = (*outIter).second->pBones;
                vector<CBone*>::iterator vecIter= pBones->begin();
                for (; vecIter != pBones->end();) {
                    dwCount = SAFE_RELEASE((*vecIter));
                    if (dwCount != 0) {
                        assert(false);
                    }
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
    { // EFFECT
        unordered_map<_wstring, EFFECT_DESC*>::iterator iter = m_mapGamePlayEffectDescription.begin();
        for (; iter != m_mapGamePlayEffectDescription.end(); ++iter) {
            EFFECT_RESOURCES* pRersources = &((*iter).second)->Resources;
            { // Meshes
                dwCount = SAFE_RELEASE(pRersources->pMesh);
                if (dwCount != 0) {
                    assert(false);
                }
            }
            { // DIFFUSE
                dwCount = SAFE_RELEASE(pRersources->pDiffuseSRV);
                if (dwCount != 0) {
                    assert(false);
                }
            }
            { // MASKING
                dwCount = SAFE_RELEASE(pRersources->pMaskingSRV);
                if (dwCount != 0) {
                    assert(false);
                }
            }
            Safe_Delete((*iter).second);
        }
        m_mapGamePlayEffectDescription.clear();
    }
    { // PARTICLE
        unordered_map<_wstring, PARTICLE_DESC*>::iterator iter = m_mapParticleDescription.begin();
        for (; iter != m_mapParticleDescription.end(); ++iter) {
            PARTICLE_RESOURCES* pRersources = &((*iter).second)->Resources;

            { // pDiffuseSRV
                dwCount = SAFE_RELEASE(pRersources->pDiffuseSRV);
                if (dwCount != 0) {
                    assert(false);
                }
            }
            { // pMaskingSRV
                dwCount = SAFE_RELEASE(pRersources->pMaskingSRV);
                if (dwCount != 0) {
                    assert(false);
                }
            }
            { // pDisolveSRV
                dwCount = SAFE_RELEASE(pRersources->pDisolveSRV);
                if (dwCount != 0) {
                    assert(false);
                }
            }
            Safe_Delete((*iter).second);
        }
        m_mapParticleDescription.clear();
    }
    SAFE_RELEASE(m_pDevice);
    SAFE_RELEASE(m_pContext);
}
