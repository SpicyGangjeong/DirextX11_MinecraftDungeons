#pragma once

#include "Editor_Define.h"
#include "Level.h"

NS_BEGIN(Engine)
class CGameObject;
NS_END

NS_BEGIN(Editor)

class CLevel_ParticleViewer final : public CLevel
{
private:
	CLevel_ParticleViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual ~CLevel_ParticleViewer() = default;

public:
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	_bool			m_bOpenLoadMenu = { false };
	_bool			m_bOpenSaveMenu = { false };
	_bool			m_bReadyToCreate = { false };
	_bool			m_bWelcome = { true };
	_string			item_Log = "LOG\n";
	const char* const m_szTexturePaths[3] = {
		"../Bin/Resources/Effect/Particle/Sprite/Diffuse/",
		"../Bin/Resources/Effect/Particle/Sprite/Mask/",
		"../Bin/Resources/Effect/Particle/Sprite/Disolve/",
	};

	const char* const m_szShaderPassKeys[ENUM_CLASS(SHADER_PASS_PARTICLE::END)] = {
		"EXPLOSION",
	};
	class CParticleDummyObject*			m_pParticle = { nullptr };
	vector<ID3D11ShaderResourceView*>*	m_pDiffuseSRVs = {};
	vector<ID3D11ShaderResourceView*>*	m_pMaskingSRVs = {};
	vector<ID3D11ShaderResourceView*>*	m_pDisolvingSRVs = {};
	vector<_string>						m_DiffuseTextureNames = {};
	vector<_string>						m_MaskingTextureNames = {};
	vector<_string>						m_DisolvingTextureNames = {};
	_int								m_iDiffuseTextureIndex = { 0 };
	_int								m_iMaskingTextureIndex = { 0 };
	_int								m_iDisolveTextureIndex = { 0 };
private:
	_int								m_iParticleName = { PARTICLE_VARIATION - 1 };

private:
	virtual HRESULT Initialize() override;
	void	Ready_Lights();
	HRESULT Ready_Layer_BackGround(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);

private:
	void Render_LoadOption();
	void Render_Log();
	void	DescribeParticle();
	HRESULT Create_Particle();
	HRESULT Save_Particle(const _char* pFileName);
	HRESULT Load_Particle(const _char* pFileName);
public:
	static CLevel_ParticleViewer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual void Free() override;
};

NS_END