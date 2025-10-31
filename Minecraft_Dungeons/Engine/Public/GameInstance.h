#pragma once
#include "Prototype_Manager.h"
#include "GameObject_Manager.h"

NS_BEGIN(Engine)

class ENGINE_DLL CGameInstance final : public CBase
{
	DECLARE_SINGLETON(CGameInstance)

private:
	CGameInstance();
	virtual ~CGameInstance() = default;

public:
	HRESULT Initialize_Engine(const ENGINE_DESC& EngineDesc, ID3D11Device** ppDevice, ID3D11DeviceContext** ppContext);
	void Update_Engine(_float fTimeDelta);
	HRESULT Draw();
	void Clear_Resources(_uint iLevelIndex);

	_float Random_Normal();
	_float Random_Float(_float fMin, _float fMax);
	_int   Random_Int(_int iMin, _int iMax);

#pragma region GRAPHIC_DEVICE
public:
	void Render_Begin(const _float4* pClearColor);
	void Render_End();

#pragma endregion

#pragma region TIMER_MANAGER
	_float	Get_TimeDelta(const _wstring& strTimerTag);
	HRESULT	Add_Timer(const _wstring& strTimerTag);
	void	Compute_TimeDelta(const _wstring& strTimerTag);
	void	Compute_FrameCount();
	void	Present_TimeCost() const;
#pragma endregion

#pragma region LEVEL_MANAGER
public:
	HRESULT Change_Level(class CLevel* pNewLevel);
	_uint	Get_CurrentLevelID();
	_uint	Get_NextLevelID();
	_bool	Check_LevelShouldChange();
	void	Set_LevelToChange();
#pragma endregion

#pragma region PROTOTYPE_MANAGER
	template<typename T>
	HRESULT Add_Prototype(_uint _iLevelNumber, T* _pPrototype)
	{
		if (FAILED(m_pPrototype_Manager->CPrototype_Manager::Add_Prototype<T>(_iLevelNumber, _pPrototype)))
			return E_FAIL;

		return S_OK;
	}
	template<typename T>
	T* Clone_Prototype(_uint _iLevelNumber, void* _pArg, class CGameObject* pOwner = nullptr)
	{
		return m_pPrototype_Manager->CPrototype_Manager::Clone_Prototype<T>(_iLevelNumber, _pArg, pOwner);
	}
#pragma endregion

#pragma region OBJECT_MANAGER
	template<typename T>
	HRESULT Add_GameObject_ToLayer(_uint iPrototypeLevelIndex, _uint iLayerLevelIndex, const _wstring& strLayerTag, void* pArg = nullptr, class CGameObject* pOwner = nullptr, class CGameObject** ppOut = nullptr) {

		T* pGameObject = Clone_Prototype<T>(iPrototypeLevelIndex, pArg, pOwner);
		if (nullptr == pGameObject) {
			return E_FAIL;
		}
		HRESULT hr = m_pObject_Manager->CGameObject_Manager::Add_GameObject_ToLayer(iLayerLevelIndex, strLayerTag, pGameObject);
		if (hr == S_OK && nullptr != ppOut) {
			*ppOut = pGameObject;
		}
		return hr;
	}

	class CLayer* Get_Layer(_uint iLayerLevelIndex, const _wstring& strLayerTag);
	void Render_Describe();
	//void MoveLayerTo(_uint SourceLevel, _uint DestinationLevel, const _wstring& strLayerTag);
	//void MovePlayerReosorcesToLayer(_uint SourceLevel, _uint DestinationLevel);
	void Clear_Objects_With_Layers(_uint iLevelIndex);
	//void Clear_Designated_Layer(_uint iLayerLevelIndex, _wstring strLayerTag);
#pragma endregion


#pragma region RENDERER
	HRESULT Add_RenderGroup(RENDER eRenderGroup, class CGameObject* pRenderObject, _float4& vPos, _float fCullRadius);
	void Render_PreShadow();

#pragma endregion

#pragma region ASSET_MANAGER
	HRESULT Load_FileNames(const _wstring& wstrFolderKey, const _char* pFolderPath);
	vector<_string>* Find_FileNames(const _wstring& wstrFolderKey);
	_int Get_FileNamesIndex(const _wstring& wstrFolderKey, const _char* pFileName);
	HRESULT Load_Font(const _tchar* pFontFilePath, const _wstring& wstrFontKey);
	HRESULT Render_Font(const _wstring& strFontKey, const _tchar* pText, const _float2& vPosition, _fvector vColorr = XMVectorSet(1.f, 1.f, 1.f, 1.f));
	HRESULT Load_Cells(const _tchar* pNavigationDataFiles, const _wstring& wstrTextureKey);
	vector<class CCell*>* Find_Cells(const _wstring& wstrTextureKey);
	HRESULT Load_SRV(const _char* szPath, ID3D11ShaderResourceView** ppSRV);
	HRESULT Load_Texture(TEXTURE eType, const _tchar* pTextureFilePath, _wstring wstrTextureKey, _uint iNumTextures);
	vector<ID3D11ShaderResourceView*>* Find_Textures(_wstring wstrTextureKey);
	HRESULT Load_Shader_Effects(const _tchar* pShaderFilePath, const _wstring& wstrEffectKey, const D3D11_INPUT_ELEMENT_DESC* pElements, _uint iNumElements);
	pair<ID3DX11Effect*, vector<ID3D11InputLayout*>*>* Find_Shader_Effects(const _wstring& wstrEffectKey);
	HRESULT Load_Sound(SOUND::SD_KIND eKind, const _tchar* wstrSoundFilePath, FMOD_MODE eSoundMode = FMOD_DEFAULT);
	HRESULT Load_Model_Desc(const _char* pModelFilePath, const _wstring& wstrModelKey);
	MODEL_DESC* Find_Model_Desc(const _wstring& wstrModelKey);
#ifdef EDITOR_PROJECT
	HRESULT Load_Model_Desc(const _wstring& wstrModelKey, MODEL_DESC* pDesc);
#endif // EDITOR_PROJECT
	HRESULT Load_GamePlay_Effect(const _char* pEffectFilePath, const _wstring& wstrEffectKey);
	EFFECT_DESC* Find_GamePlay_Effect(const _wstring& wstrEffectKey);
	HRESULT Load_Particle(const _char* pParticleFilePath, const _wstring& wstrParticleKey);
	PARTICLE_DESC* Find_Particle(const _wstring& wstrParticleKey);
#pragma endregion

#pragma region KEY_MANAGER
	bool		Key_Pressing(int _iKey);
	bool		Key_Up(int _iKey);
	bool		Key_Down(int _iKey);
	_bool		Mouse_Pressing(int _iKey);
	_bool		Mouse_Up(int _iKey);
	_bool		Mouse_Down(int _iKey);
	_bool		Mouse_StartMove();
	_bool		Mouse_Moving();
	_bool		Mouse_StopMove();
#pragma endregion

#pragma region MOUSE_MANAGER
	POINT	Get_MouseViewPortPos();
	_bool	Toggle_MouseCenter();
	_float3		Get_MouseMove();
	void    Picking();
	HRESULT Ray_WorldToLocal(_fmatrix* InvWorldMatrix);
	_bool   MousePicking_InLocalSpace(const _float3& vPointA, const _float3& vPointB, const _float3& vPointC, _float3& pOut);
	_bool   MousePicking_InWorldSpace(const _float3& vPointA, const _float3& vPointB, const _float3& vPointC, _float3& pOut);
	void Mouse_Render();
#pragma endregion

#pragma region PIPELINE
	void Set_Transform(D3DTS eState, _fmatrix TransformStateMatrix);
	const _float4x4* Get_Transform_Float4x4(D3DTS eState);
	_matrix Get_Transform_Matrix(D3DTS eState);
	const _float4x4* Get_Transform_Float4x4_Inverse(D3DTS eState);
	_matrix Get_Transform_Matrix_Inverse(D3DTS eState);
	const _float4* Get_CamPosition();
	const _vector Get_CamXMPosition();
#pragma endregion
#pragma region LIGHT_MANAGER
	HRESULT On_Light(_uint iLevel, const _wstring& wstrLightKey, const LIGHT_DESC& LightDesc, class CLight** ppOut);
	HRESULT Off_Light(_uint iLevel, const _wstring& wstrLightKey);
	HRESULT Render_Lights(class CShader* pShader, class CVIBuffer* pVIBuffer);
#pragma endregion
#pragma region COLLIDER_MANAGER
	HRESULT Add_ColliderGroup(_uint iColliderGroup, class CCollider* pBounding);
	void	Refresh_Collider_Manager();
	void	Collide(_uint iCollideGroupA, _uint iCollideGroupB);
#pragma endregion
#pragma region OBSTACLE_MANAGER
	HRESULT Register_Region(_float2 vCurrentPos, _float vRadius);
	HRESULT IsMove(_fvector vCurrentPos, _fvector vCurrentDir, _float fRadius, _vector& vCorrectDir);
#pragma endregion
#pragma region RENDERTARGET_MANAGER
	HRESULT Add_RenderTarget(const _wstring& strRenderTargetKey, _uint iSizeX, _uint iSizeY, DXGI_FORMAT ePixelFormat, const _float4& vClearColor);
	HRESULT Add_MRT(const _wstring& strMultiRenderTargetKey, const _wstring& strRenderTargetKey);
	HRESULT Begin_MRT(const _wstring& strMultiRenderTargetKey, ID3D11DepthStencilView* pDSV = nullptr);
	HRESULT End_MRT();
	HRESULT Copy_RenderTarget(const _wstring& strTargetTag, ID3D11Texture2D* pTexture2D);
	HRESULT Bind_RenderTarget(const _wstring& strTargetTag, class CShader* pShader, const _char* pConstantName);
#ifdef _DEBUG
	HRESULT Ready_RenderTarget_Debug(const _wstring& strTargetTag, _float fX, _float fY, _float fSizeX, _float fSizeY);
	HRESULT Render_RenderTarget_Debug(const _wstring& strMRTTag, class CShader* pShader, class CVIBuffer_Rect* pVIBuffer);
#endif // _DEBUG
#pragma endregion
#pragma region CAMERA_MANAGER
	HRESULT Clear_Cameras(_uint iLevel);
	HRESULT Release_Camera(_uint iLevel, const _wstring& wstrCameraKey);
	HRESULT Add_Camera(_uint iLevel, class CCamera* pCamera, const _wstring& strCameraKey);
	HRESULT Bind_Camera(_uint iLevel, const _wstring& strCameraKey, _bool bIgnorePriority);
	HRESULT IsBinded_Camera(const _wstring& strCameraKey);
	const _float* Get_CurrentCameraFar();
#pragma endregion

#pragma region SHADOW
	HRESULT Ready_Shadow_Light(const SHADOW_LIGHT_DESC& Desc);
	HRESULT Bind_Shadow_Resource(class CShader* pShader, const _char* pConstantName, D3DTS eType) const;
	const _float4x4* Get_ShadowMatricesPtr();
	const SHADOW_LIGHT_DESC* Get_ShadowDesc();
#pragma endregion
#pragma region SOUND_MANAGER
	void Sound_Play(SOUND::SD_KIND eSoundKind, SD_CHANNEL_GROUP eSoundChannel, _bool bRepeat, _bool bIgnoreStackingSound, _float fVolume = 1.f);
	void Sound_Play_3DPos(SOUND::SD_KIND eSoundKind, SD_CHANNEL_GROUP eSoundChannel, _float3& refSpeaker, _float fMin = 3.f, _float fMax = 20.f, _bool bRepeat = false);
	void Sound_Pause_Channel(SD_CHANNEL_GROUP eSoundChannel, bool bPause); // 채널 일시정지
	void Sound_Set3DListenerPos(class CTransform* pTransform);
	void Sound_StopChannel(SD_CHANNEL_GROUP eSoundChannel); // 특정채널 정지
	void Sound_Stop(SOUND::SD_KIND eSoundKind, SD_CHANNEL_GROUP eSoundChannel); // 특정 사운드 정지
	void Sound_StopAll(); // 전체 정지
	void Sound_SetVolume(SD_CHANNEL_GROUP eSoundChannel, float fVolume);
#pragma endregion

private:
	class CGraphic_Device*			m_pGraphic_Device = { nullptr };
	class CTimer_Manager*			m_pTimer_Manager = { nullptr };
	class CLevel_Manager*			m_pLevel_Manager = { nullptr };
	class CPrototype_Manager*		m_pPrototype_Manager = { nullptr };
	class CGameObject_Manager*		m_pObject_Manager = { nullptr };
	class CRenderer*				m_pRenderer = { nullptr };
	class CSound_Manager*			m_pSound_Manager = { nullptr };
	class CAsset_Manager*			m_pAsset_Manager = { nullptr };
	class CMouse_Manager*			m_pMouse_Manager = { nullptr };
	class CKey_Manager*				m_pKey_Manager = { nullptr };
	class CPipeLine*				m_pPipeLine = { nullptr };
	class CLight_Manager*			m_pLight_Manager = { nullptr };
	class CCollider_Manager*		m_pCollider_Manager = { nullptr };
	class CObstacle_Manager*		m_pObstacle_Manager = { nullptr };
	class CRenderTarget_Manager*	m_pRenderTarget_Manager = { nullptr };
	class CCamera_Manager*			m_pCamera_Manager = { nullptr };
	class CShadow*					m_pShadow = { nullptr };
#ifdef _DEBUG
private:
	_float							m_fTimer_PriorityUpdate = { 0.f };
	_float							m_fTimer_Update = { 0.f };
	_float							m_fTimer_LateUpdate = { 0.f };
	_float							m_fTimer_DrawCall = { 0.f };
	_float							m_fTimer_Present = { 0.f };
	_float							m_fTimer_FrameCount = { 0.f };
#endif // _DEBUG

public:
	void Release_Engine();
	virtual void Free() override;
};

NS_END