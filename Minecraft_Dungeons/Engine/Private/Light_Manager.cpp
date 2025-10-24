#include "pch.h"
#include "Light_Manager.h"
#include "Light.h"

CLight_Manager::CLight_Manager()
{
}

HRESULT CLight_Manager::On_Light(_uint iLevel, const _wstring& wstrLightKey, const LIGHT_DESC& LightDesc)
{
    CLight* pLight = Find_Light(iLevel, wstrLightKey);
    if (nullptr != pLight) {
        return E_FAIL;
    }
    pLight = CLight::Create(LightDesc);
    if (nullptr == pLight){
        return E_FAIL;
    }
    m_pLights[iLevel].emplace(wstrLightKey, pLight);
    return S_OK;
}

HRESULT CLight_Manager::Off_Light(_uint iLevel, const _wstring& wstrLightKey)
{
    map<_wstring, CLight*>::iterator iter = m_pLights[iLevel].find(wstrLightKey);
    if (iter == m_pLights[iLevel].end()) {
        return E_FAIL;
    }
    SAFE_RELEASE((*iter).second);
    m_pLights[iLevel].erase(iter);
    return S_OK;
}

HRESULT CLight_Manager::Render_Lights(CShader* pShader, CVIBuffer* pVIBuffer)
{
    for (_uint i = 0; i < m_iNumLevel; ++i) {
        for (auto& pairLight : m_pLights[i])
        {
            if (FAILED((pairLight.second)->Render(pShader, pVIBuffer))) {
                return E_FAIL;
            }
        }
    }

    return S_OK;
}

HRESULT CLight_Manager::Change_Level(_uint iLevel)
{
    for (auto& pairLight : m_pLights[iLevel]) {
        SAFE_RELEASE(pairLight.second);
    } m_pLights[iLevel].clear();
    return S_OK;
}

CLight* CLight_Manager::Find_Light(_uint iLevel, const _wstring& wstrLightKey)
{
    map<_wstring, CLight*>::iterator iter = m_pLights[iLevel].find(wstrLightKey);
    if (iter == m_pLights[iLevel].end()) {
        return nullptr;
    }
    return iter->second;
}

HRESULT CLight_Manager::Initialize(_uint iLevelNumber)
{
    m_iNumLevel = iLevelNumber;
    m_pLights = new map<_wstring, class CLight*>[iLevelNumber];
    return S_OK;
}

CLight_Manager* CLight_Manager::Create(_uint iLevelNumber)
{
    CLight_Manager* pInstance = new CLight_Manager();
    if (FAILED(pInstance->Initialize(iLevelNumber))) {
        SAFE_RELEASE(pInstance);
    }
    return pInstance;
}

void CLight_Manager::Free()
{
    __super::Free();

    for (_uint i = 0; i < m_iNumLevel; ++i) {
        for (auto& pairLight : m_pLights[i]) {
            SAFE_RELEASE(pairLight.second);
        } m_pLights[i].clear();
    }
}
