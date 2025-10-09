#pragma once

#include "Editor_Define.h"
#include "Level.h"

NS_BEGIN(Engine)
class CGameObject;
NS_END

NS_BEGIN(Editor)

class CLevel_EffectViewer final : public CLevel
{
private:
	CLevel_EffectViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual ~CLevel_EffectViewer() = default;

public:
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	_bool							m_bOpenLoadMenu = { false };
	_bool							m_bOpenSaveMenu = { false };
	_bool							m_bWelcome = { true };
	_bool							m_bSaved = { false };
	_string item_Log = "LOG\n";
	const char* const m_szMeshPaths[EFFECT_MESH_CNT] = {
		/*00*/	"../Bin/Resources/Effect/Meshes/circle_trail.fbx",
		/*00*/	"../Bin/Resources/Effect/Meshes/dash_trail.fbx",
		/*00*/	"../Bin/Resources/Effect/Meshes/shadow_dot_trail.fbx",
	};

	const char* const m_szMeshKeys[EFFECT_MESH_CNT] = {
		/*00*/		"Mesh_Trail_Circle",
		/*00*/		"Mesh_Trail_Dash",
		/*00*/		"Mesh_Trail_ShadowDot",
	};

private:
	vector<CMesh*>* m_pMeshes = { nullptr };
	class CEffectObject* m_pObject = { nullptr };
private:
	virtual HRESULT Initialize() override;
	void	Ready_Lights();
	HRESULT Ready_Layer_BackGround(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);
private:
	HRESULT Assimp_Mesh_Load(const _char* pModelFilePath);
	HRESULT Ready_Meshes(const aiScene* pAIScene);
	HRESULT Create_Object();
	void Render_LoadOption();
public:
	static CLevel_EffectViewer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual void Free() override;
};

NS_END