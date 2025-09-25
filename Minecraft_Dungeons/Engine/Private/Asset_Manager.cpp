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

HRESULT CAsset_Manager::Load_Font(const _tchar* pFontFilePath, const _wstring& wstrFontKey)
{
    if (nullptr != Find_Font(wstrFontKey)) {
        return E_FAIL;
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
        return E_FAIL;
    }

    return pFont->Render_Font(pText, vPosition, vColor);
}

HRESULT CAsset_Manager::Load_Cells(const _tchar* pNavigationDataFiles, const _wstring& wstrTextureKey)
{
    if (nullptr != Find_Cells(wstrTextureKey)) {
        return E_FAIL;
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

HRESULT CAsset_Manager::Load_Texture(TEXTURE eType, const _tchar* pTextureFilePath, const _wstring& wstrTextureKey, _uint iNumTextures)
{
    if (nullptr != Find_Textures(wstrTextureKey)) {
        return E_FAIL;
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

HRESULT CAsset_Manager::Load_Model_Desc(const _char* pModelFilePath, const _wstring& wstrModelKey)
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

HRESULT CAsset_Manager::Load_Model_Desc(const _wstring& wstrModelKey, MODEL_DESC* pDesc)
{
    MODEL_DESC* pSearchDesc = Find_Model_Desc(wstrModelKey);
    if (pSearchDesc != nullptr) {
        return E_FAIL;
    }
    m_mapModelDescription.emplace(wstrModelKey, pDesc);
    return S_OK;
}
//
//HRESULT CAsset_Manager::Add_RenderState(RENDERSTATE eRenderState, const _wstring& wstrRenderStateTag, void* pDesc)
//{
//    void* pResult = { nullptr };
//    if (FAILED(Find_RenderState(eRenderState, wstrRenderStateTag, &pResult))) {
//        // 없음
//        switch (eRenderState) {
//        case RENDERSTATE::RASTERIZE:
//        {
//            ID3D11RasterizerState* pOut = { nullptr };
//            if (FAILED(m_pDevice->CreateRasterizerState(static_cast<D3D11_RASTERIZER_DESC*>(pDesc), &pOut))) {
//                return E_FAIL;
//            }
//            m_mapRasterizerStates.emplace(wstrRenderStateTag, pOut);
//        }
//        break;
//        case RENDERSTATE::BLEND:
//        {
//            ID3D11BlendState* pOut = { nullptr };
//            if (FAILED(m_pDevice->CreateBlendState(static_cast<D3D11_BLEND_DESC*>(pDesc), &pOut))) {
//                return E_FAIL;
//            }
//            m_mapBlendStates.emplace(wstrRenderStateTag, pOut);
//        }
//        break;
//        case RENDERSTATE::DEPTHSTENCIL:
//        {
//            ID3D11DepthStencilState* pOut = { nullptr };
//            m_pDevice->CreateDepthStencilState(static_cast<D3D11_DEPTH_STENCIL_DESC*>(pDesc), &pOut);
//            m_mapDepthStencilState.emplace(wstrRenderStateTag, pOut);
//        }
//        break;
//        default:
//            return E_FAIL;
//            break;
//        }
//    }
//    else {
//        if (nullptr == pResult) {
//            assert(false); // 찾았는데 없으면? 어?
//        }
//        return E_FAIL;
//    }
//    return S_OK;
//}
//
//HRESULT CAsset_Manager::Set_RenderState(RENDERSTATE eRenderState, const _wstring& wstrRenderStateTag)
//{
//    void* pResult = { nullptr };
//    if (FAILED(Find_RenderState(eRenderState, wstrRenderStateTag, &pResult))) {
//        return E_FAIL;
//    }
//    else {
//        if (nullptr == pResult) {
//            assert(false); // 찾았는데 없으면? 어?
//            return E_FAIL;
//        }
//        switch (eRenderState) {
//        case RENDERSTATE::RASTERIZE:
//            m_pContext->RSSetState(static_cast<ID3D11RasterizerState*>(pResult));
//            return S_OK;
//            break;
//        case RENDERSTATE::BLEND:
//        {
//            _float blendfactor[4] = { 0.f, 0.f, 0.f, 0.f }; // 보통 안씀
//            m_pContext->OMSetBlendState(static_cast<ID3D11BlendState*>(pResult), blendfactor, 0xffffffff); // 마스킹도 보통은 안씀
//            return S_OK;
//        }
//        break;
//        case RENDERSTATE::DEPTHSTENCIL:
//            //m_pContext->OMSetDepthStencilState(static_cast<ID3D11DepthStencilState*>(pResult), 1);
//            return S_OK;
//            break;
//        default:
//            return E_FAIL;
//            break;
//        }
//    }
//}
//
//HRESULT CAsset_Manager::Find_RenderState(RENDERSTATE eRenderState, const _wstring& wstrRenderStateTag, void** ppOut)
//{
//    HRESULT hr = E_FAIL;
//    switch (eRenderState) {
//    case RENDERSTATE::RASTERIZE:
//    {
//        unordered_map<_wstring, ID3D11RasterizerState*>::iterator iter = m_mapRasterizerStates.find(wstrRenderStateTag);
//        if (iter != m_mapRasterizerStates.end()) {
//            *ppOut = (*iter).second;
//            hr = S_OK;
//        }
//    }
//    break;
//    case RENDERSTATE::BLEND:
//    {
//        unordered_map<_wstring, ID3D11BlendState*>::iterator iter = m_mapBlendStates.find(wstrRenderStateTag);
//        if (iter != m_mapBlendStates.end()) {
//            *ppOut = (*iter).second;
//            hr = S_OK;
//        }
//    }
//    break;
//    case RENDERSTATE::DEPTHSTENCIL:
//    {
//        unordered_map<_wstring, ID3D11DepthStencilState*>::iterator iter = m_mapDepthStencilState.find(wstrRenderStateTag);
//        if (iter != m_mapDepthStencilState.end()) {
//            *ppOut = (*iter).second;
//            hr = S_OK;
//        }
//    }
//    break;
//    default:
//        return hr;
//        break;
//    }
//    return hr;
//}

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
    //Describe
    //{
    //    {
    //        D3D11_RASTERIZER_DESC rsDesc = {};
    //        rsDesc.FillMode = D3D11_FILL_SOLID;
    //        rsDesc.CullMode = D3D11_CULL_NONE;
    //        rsDesc.FrontCounterClockwise = false;
    //        rsDesc.DepthClipEnable = true;
    //        Add_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_NOCULL"), &rsDesc);
    //    }
    //    {
    //        D3D11_RASTERIZER_DESC rsDesc = {};
    //        rsDesc.FillMode = D3D11_FILL_WIREFRAME;
    //        rsDesc.CullMode = D3D11_CULL_NONE;
    //        rsDesc.FrontCounterClockwise = false;
    //        rsDesc.DepthBias = 0;
    //        rsDesc.SlopeScaledDepthBias = 0.f;
    //        rsDesc.DepthBiasClamp = 0.f;
    //        rsDesc.DepthClipEnable = true;
    //        rsDesc.ScissorEnable = false;
    //        rsDesc.MultisampleEnable = false;
    //        rsDesc.AntialiasedLineEnable = false;
    //        Add_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_NOCULL_WIREFRAME"), &rsDesc);
    //    }
    //    {
    //        D3D11_RASTERIZER_DESC rsDesc = {};
    //        rsDesc.FillMode = D3D11_FILL_SOLID;
    //        rsDesc.CullMode = D3D11_CULL_BACK;
    //        rsDesc.FrontCounterClockwise = false;
    //        rsDesc.DepthClipEnable = true;
    //        rsDesc.ScissorEnable = true;
    //        Add_RenderState(RENDERSTATE::RASTERIZE, TEXT("RS_SCISSOR"), &rsDesc);
    //    }
        //{
        //    D3D11_BLEND_DESC bsDesc = {};
        //    bsDesc.AlphaToCoverageEnable = FALSE;
        //    bsDesc.IndependentBlendEnable = FALSE;
        //    bsDesc.RenderTarget[0].BlendEnable = TRUE;
        //    bsDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
        //    bsDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
        //    bsDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
        //    bsDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
        //    bsDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
        //    bsDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
        //    bsDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
        //    Add_RenderState(RENDERSTATE::BLEND, TEXT("BS_BASIC"), &bsDesc);
        //}
        //{
            //typedef struct D3D11_DEPTH_STENCIL_DESC
            //{
            //	BOOL DepthEnable;
            //	D3D11_DEPTH_WRITE_MASK DepthWriteMask;
            //	D3D11_COMPARISON_FUNC DepthFunc;
            //	BOOL StencilEnable;
            //	UINT8 StencilReadMask;
            //	UINT8 StencilWriteMask;
            //	D3D11_DEPTH_STENCILOP_DESC FrontFace;
            //	D3D11_DEPTH_STENCILOP_DESC BackFace;
            //} 	D3D11_DEPTH_STENCIL_DESC;

            //D3D11_DEPTH_STENCILOP_DESC allFaceDesc = {};
            //allFaceDesc.StencilFailOp		= D3D11_STENCIL_OP::D3D11_STENCIL_OP_KEEP;
            //allFaceDesc.StencilDepthFailOp= D3D11_STENCIL_OP::D3D11_STENCIL_OP_KEEP;
            //allFaceDesc.StencilPassOp		= D3D11_STENCIL_OP::D3D11_STENCIL_OP_KEEP;
            //allFaceDesc.StencilFunc = D3D11_COMPARISON_FUNC::D3D11_COMPARISON_ALWAYS;

            //D3D11_DEPTH_STENCIL_DESC dsDesc = {};
            //dsDesc.DepthEnable = FALSE;
            //dsDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK::D3D11_DEPTH_WRITE_MASK_ZERO;
            //dsDesc.DepthFunc = D3D11_COMPARISON_FUNC::D3D11_COMPARISON_LESS;
            //dsDesc.StencilEnable = TRUE;
            //dsDesc.StencilReadMask = 0xff;
            //dsDesc.StencilWriteMask = 0xff;
            //dsDesc.FrontFace = allFaceDesc;
            //dsDesc.BackFace = allFaceDesc;

            //Add_RenderState(RENDERSTATE::DEPTHSTENCIL, TEXT("DS_UI"), &dsDesc);
    //    }
    //}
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
        unordered_map<_wstring, pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*>>::iterator iter = m_mapEffects.begin();
        for (; iter != m_mapEffects.end();) {
            pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*> pairShaderInfo = (*iter).second;
            vector<ID3D11InputLayout*>::iterator vecIter = pairShaderInfo.second->begin();
            for (; vecIter != pairShaderInfo.second->end();) {
                dwCount = SAFE_RELEASE((*vecIter));
                //if (dwCount != 0) {
                //    assert(false);
                //}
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
    //{// States
    //    for (auto& iter : m_mapRasterizerStates) {
    //        SAFE_RELEASE((iter).second);
    //    }
    //    m_mapRasterizerStates.clear();

    //    for (auto& iter : m_mapBlendStates) {
    //        SAFE_RELEASE((iter).second);
    //    }
    //    m_mapBlendStates.clear();

    //    for (auto& iter : m_mapDepthStencilState) {
    //        SAFE_RELEASE((iter).second);
    //    }
    //    m_mapDepthStencilState.clear();

    //}

    SAFE_RELEASE(m_pDevice);
    SAFE_RELEASE(m_pContext);
}
