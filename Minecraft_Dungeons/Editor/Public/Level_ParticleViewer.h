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

	const char* const m_szShaderPassKeys[ENUM_CLASS(SHADER_PASS_PARTICLE::END)] = {
		"EXPLOSION",
	};
	class CParticleDummyObject* m_pParticle = { nullptr };
private:
	_int		m_iParticleName = { EFFECT_VARIATION - 1 };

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