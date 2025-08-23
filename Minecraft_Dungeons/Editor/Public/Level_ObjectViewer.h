#pragma once

#include "Editor_Define.h"
#include "Level.h"
#include "Model.h"

NS_BEGIN(Engine)
class CGameObject;
NS_END

NS_BEGIN(Editor)

class CLevel_ObjectViewer final : public CLevel
{
private:
	CLevel_ObjectViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual ~CLevel_ObjectViewer() = default;

public:
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	MODEL_DESC						m_Desc = {};
	_bool							m_bOpenLoadMenu = { false };
	_bool							m_bOpenSaveMenu = { false };
	_bool							m_bWelcome = { true };

	class CDummyObject* m_pSelectedObject = { nullptr };
	_char m_szPath[_MAX_PATH] = "../Bin/Resources/Models/Fiona/Fiona.fbx";

private:
	virtual HRESULT Initialize() override;
	HRESULT Ready_Lights();
	HRESULT Ready_Layer_BackGround(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Cubes(const _wstring& strLayerTag);
	HRESULT Render_Welcome();
	HRESULT Render_ObjectOption();

private: // MODEL_DESC
	HRESULT Load_Model(const _char* pModelFilePath, MODEL eType, _fmatrix& PreTransformMatrix);
	HRESULT Load_Model(const _char* pModelFilePath);
	HRESULT Save_Model(const _char* pModelFilePath);

public:
	static CLevel_ObjectViewer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual void Free() override;
};

NS_END