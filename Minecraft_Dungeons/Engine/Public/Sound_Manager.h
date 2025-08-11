#pragma once
#include "Base.h"

NS_BEGIN(Engine)

class CSound_Manager final :
    public CBase
{
public:
    static  System* s_pSystem;
    static  list<Channel*> s_listChannel[ENUM_CLASS(SD_CHANNEL_GROUP::END)];
    static  _string s_ArrChannelName[ENUM_CLASS(SD_CHANNEL_GROUP::END)];
    static  Sound* s_ArrSounds[ENUM_CLASS(SD_KIND::END)];

private:
    CSound_Manager(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
    virtual ~CSound_Manager() = default;

public:
    HRESULT Update();
    void Sound_Play(SD_KIND eSoundKind, SD_CHANNEL_GROUP eSoundChannel, _bool bRepeat = false);
    void Sound_Play_3DPos(SD_KIND eSoundKind, SD_CHANNEL_GROUP eSoundChannel, _float3& refSpeaker, _float fMin = 3.f, _float fMax = 20.f, _bool bRepeat = false);
    void Sound_Pause_Channel(SD_CHANNEL_GROUP eSoundChannel, bool bPause);
    void Sound_Set3DListenerPos(class CTransform* pTransform);
    void Sound_SetStop(SD_CHANNEL_GROUP eSoundChannel); // 특정채널 정지
    void Sound_Stop(SD_KIND eSoundKind, SD_CHANNEL_GROUP eSoundChannel); // 특정 사운드 정지
    void Sound_StopAll(); // 전체 정지
    void Sound_SetVolume(SD_CHANNEL_GROUP eSoundChannel, float fVolume);
    void Sound_Test();
private:
    ID3D11Device* m_pDevice = { nullptr };
    ID3D11DeviceContext* m_pContext = { nullptr };
    class CGameInstance* m_pGameInstance = { nullptr };
    bool    m_bNoSound = { false };

private:
    HRESULT Initialize();

public:
    static CSound_Manager* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext);
    virtual void Free() override;
};

NS_END