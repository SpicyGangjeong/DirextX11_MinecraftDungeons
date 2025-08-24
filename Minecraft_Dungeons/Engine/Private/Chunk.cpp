#include "pch.h"
#include "Chunk.h"
#include "GameInstance.h"

CChunk::CChunk(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
    : m_pDevice{ pDevice }
    , m_pContext{ pContext }
    , m_pGameInstance{ CGameInstance::GetInstance() }
{
    SAFE_ADDREF(m_pGameInstance);
    SAFE_ADDREF(m_pDevice);
    SAFE_ADDREF(m_pContext);
}

void CChunk::Enable_AllMarker()
{
}

CChunk* CChunk::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, _uint eLevelID, _point ptChunkCoord, _point ptChunkSize)
{
    CChunk* pInstance = new CChunk(pDevice, pContext);

    if (FAILED(pInstance->Initialize(eLevelID, ptChunkCoord, ptChunkSize)))
    {
        MSG_BOX("Failed to Created : CChunk");
        SAFE_RELEASE(pInstance);
    }

    return pInstance;
}

HRESULT CChunk::Initialize(_uint eLevelID, _point ptChunkCoord, _point ptChunkSize)
{
    m_iID = eLevelID;
    m_ptChunkCoord = ptChunkCoord;
    m_ptChunkSize = ptChunkSize;
    return S_OK;
}

void CChunk::Update(_float fTimeDelta)
{
}

void CChunk::Free()
{
    __super::Free();

    SAFE_RELEASE(m_pGameInstance);
    SAFE_RELEASE(m_pDevice);
    SAFE_RELEASE(m_pContext);
}