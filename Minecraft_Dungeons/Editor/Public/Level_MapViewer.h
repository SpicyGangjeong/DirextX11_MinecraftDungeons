#pragma once

#include "Editor_Define.h"
#include "Level.h"
#include "Model.h"

NS_BEGIN(Engine)
class CGameObject;
NS_END

NS_BEGIN(Editor)

class CLevel_MapViewer final : public CLevel
{
private:
	CLevel_MapViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual ~CLevel_MapViewer() = default;

public:
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	MODEL_DESC						m_Desc = {};
	_bool							m_bOpenLoadMenu = { false };
	_bool							m_bOpenSaveMenu = { false };
	_bool							m_bWelcome = { true };

	_char m_szPath[_MAX_PATH] = "../Bin/Resources/Maps/Decompressed.txt";

private:
	virtual HRESULT Initialize() override;
	HRESULT Ready_Lights();
	HRESULT Ready_Layer_BackGround(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Cubes(const _wstring& strLayerTag);
	HRESULT Render_Welcome();
	HRESULT Render_MapOption();

private: // MODEL_DESC
	HRESULT Load_Map(const _char* pMapFilePath);
	HRESULT Save_Map(const _char* pMapFilePath);
	size_t Get_FastIndex(int x, int y, int z, int X, int Y, int Z);
public:
	static CLevel_MapViewer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual void Free() override;
};

NS_END