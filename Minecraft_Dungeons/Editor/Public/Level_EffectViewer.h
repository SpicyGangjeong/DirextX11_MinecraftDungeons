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
	_bool			m_bOpenLoadMenu = { false };
	_bool			m_bOpenSaveMenu = { false };
	_bool			m_bWelcome = { true };
	_bool			m_bReadyToCreate = { false };
	_bool			m_bSaved = { false };
	_string			item_Log = "LOG\n";
	const char* const m_szTexturePaths[2] = {
		"../Bin/Resources/Effect/Diffuse/",
		"../Bin/Resources/Effect/Masking/",
	};

	const char* const m_szMeshPaths[EFFECT_MESH_CNT] = {
		/* 00 */	"../Bin/Resources/Effect/Meshes/circle_trail.fbx",
		/* 01 */	"../Bin/Resources/Effect/Meshes/dash_trail.fbx",
		/* 02 */	"../Bin/Resources/Effect/Meshes/shadow_dot_trail.fbx",
		/* 03 */	"../Bin/Resources/Effect/Meshes/fm_a_lightning_002.fbx",
		/* 04 */	"../Bin/Resources/Effect/Meshes/fm_j_lightning_01.fbx",
		/* 05 */	"../Bin/Resources/Effect/Meshes/fm_h_circle_01_1.fbx",
		/* 06 */	"../Bin/Resources/Effect/Meshes/sk_drp_dagger_01.fbx",
		/* 07 */	"../Bin/Resources/Effect/Meshes/fm_m_drp_001.fbx",
		/* 08 */	"../Bin/Resources/Effect/Meshes/sk_n_drp_cloneblow_dash_01.fbx",
		/* 09 */	"../Bin/Resources/Effect/Meshes/fm_a_hemisphere_003.fbx",
		/* 10 */	"../Bin/Resources/Effect/Meshes/fm_c_square_001.fbx",
		/* 11 */	"../Bin/Resources/Effect/Meshes/fm_c_square_002.fbx",
		/* 12 */	"../Bin/Resources/Effect/Meshes/fm_c_square_003.fbx",
		/* 13 */	"../Bin/Resources/Effect/Meshes/fm_i_cylinder_01.fbx",
		/* 14 */	"../Bin/Resources/Effect/Meshes/fm_d_cylinder_019.fbx",
		/* 15 */	"../Bin/Resources/Effect/Meshes/fm_d_cylinder_008.fbx",
		/* 16 */	"../Bin/Resources/Effect/Meshes/fm_d_electric_04_vertexcolor.fbx",
		/* 17 */	"../Bin/Resources/Effect/Meshes/fm_d_electric_05_vertexcolor.fbx",
		/* 18 */	"../Bin/Resources/Effect/Meshes/fm_d_electric_06_vertexcolor.fbx",	
		/* 19 */	"../Bin/Resources/Effect/Meshes/fm_g_sphere_01.fbx",
		/* 20 */	"../Bin/Resources/Effect/Meshes/sm_n_MyRing_002.fbx",
		/* 21 */	"../Bin/Resources/Effect/Meshes/fm_d_sphere_001.fbx",
		/* 22 */	"../Bin/Resources/Effect/Meshes/fm_d_Myline_033.fbx",
		/* 23 */	"../Bin/Resources/Effect/Meshes/fm_d_line_033.fbx",
		/* 24 */	"../Bin/Resources/Effect/Meshes/fm_c_screwfront_001.fbx",
		/* 25 */	"../Bin/Resources/Effect/Meshes/fm_c_sphere_006.fbx",
		/* 26 */	"../Bin/Resources/Effect/Meshes/fm_e_screwicorn_001.fbx",
		/* 27 */	"../Bin/Resources/Effect/Meshes/fm_e_screw_001.fbx",
		/* 28 */	"../Bin/Resources/Effect/Meshes/fm_e_screw_002.fbx",
		/* 29 */	"../Bin/Resources/Effect/Meshes/fm_e_screw_003.fbx",
		/* 30 */	"../Bin/Resources/Effect/Meshes/fm_e_screw_004.fbx",
		/* 31 */	"../Bin/Resources/Effect/Meshes/fm_c_screwrandom_002.fbx",
		/* 32 */	"../Bin/Resources/Effect/Meshes/fm_d_cracklight_010.fbx",
		/* 33 */	"../Bin/Resources/Effect/Meshes/fm_b_circle_002.fbx",
		/* 34 */	"../Bin/Resources/Effect/Meshes/circle_trail_01.fbx",
		/* 35 */	"../Bin/Resources/Effect/Meshes/fm_x_cube_001.fbx",
		/* 36 */	"../Bin/Resources/Effect/Meshes/fm_g_gear_02.fbx",
		/* 37 */	"../Bin/Resources/Effect/Meshes/fm_k_gst_debris_03.fbx",
		/* 38 */	"../Bin/Resources/Effect/Meshes/fm_h_hammer_02_1.fbx",
		/* 39 */	"../Bin/Resources/Effect/Meshes/fm_r_cylinder_01_01_sm.fbx",
		/* 40 */	"../Bin/Resources/Effect/Meshes/fm_g_pillar_01.fbx",
		/* 41 */	"../Bin/Resources/Effect/Meshes/sm_n_decal_03.fbx",
		/* 42 */	"../Bin/Resources/Effect/Meshes/fm_m_ring_001.fbx",
	};

	const char* const m_szShaderPassKeys[ENUM_CLASS(SHADER_PASS_MESH::END)] = {
		"DEFAULT",
		"SHADOW",
		"SKYBOX",
		"ALPHABLEND",
		"EFFECT_ALPHABLEND",
		"EFFECT_BLEND",
		"EFFECT_ALPHABLEND_CULL",
		"EFFECT_BLEND_CULL",
		"CAPTURE",
		"BLUR",
		"EFFECT_ALPHABLEND_UVMOVE",
	};

private:
	vector<ID3D11ShaderResourceView*>*	m_pDiffuseSRVs = {};
	vector<ID3D11ShaderResourceView*>*	m_pMaskingSRVs = {};
	vector<_string>						m_DiffuseTextureNames = {};
	vector<_string>						m_MaskingTextureNames = {};
	vector<CMesh*>						m_Meshes = {};
	class CEffectDummyObject*			m_pEffect = { nullptr };

	_int		m_iCurrentMeshIndex = { EFFECT_MESH_CNT - 1 };
	_int		m_iMaskingTextureIndex = { 0 };
	_int		m_iDiffuseTextureIndex = { 0 };
	_int		m_iEffectName = { EFFECT_VARIATION - 1};

private:
	virtual HRESULT Initialize() override;
	void	Ready_Lights();
	HRESULT Ready_Layer_BackGround(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);
	HRESULT ParseAll();
	HRESULT ParsingBehavior(_uint iEffectIndex);
	HRESULT Render_Log();

private:
	HRESULT Assimp_Mesh_Load(const _char* pModelFilePath, _int iIndex);
	HRESULT Ready_Meshes(const aiScene* pAIScene, _int iIndex);
	HRESULT Create_Effect();
	_matrix Calculate_InitialMatrix(_int iIndex);
	void	Render_LoadOption();
	void	DescribeEffect();
	HRESULT Save_Effect(const _char* pFileName);
	HRESULT Load_Effect(const _char* pFileName);
public:
	static CLevel_EffectViewer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual void Free() override;
};

NS_END