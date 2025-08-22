#pragma once

#include "Editor_Define.h"
#include "Level.h"

NS_BEGIN(Engine)
class CGameObject;
NS_END

NS_BEGIN(Editor)

class CLevel_ObjectViewer final : public CLevel
{
private:
	enum class EDITOR_MOUSE_STATE { IDLE, GRAB, END };
	enum class EDITOR_CURRENT_SELECT { IDLE, CHUNK, OBJECT, END };

public:
	enum class EDITOR_STATE { IDLE, INITIALIZE, LOADING, SAVING, END };
	static const _wstring	s_wstrSaveLevelsArr[ENUM_CLASS(LEVELPATH::END)];
	static _char 			s_szFileName[32];
	static _uint			s_iLevelSelected;
	static _point			s_ptPoint;
	static EDITOR_STATE		s_eEditorState;

private:
	CLevel_ObjectViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual ~CLevel_ObjectViewer() = default;

public:
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	EDITOR_MOUSE_STATE				m_eEMouseState = { };
	EDITOR_CURRENT_SELECT			m_eECurrentSelect = { };
	LEVELPATH						m_eLevelPath = {};
	_bool							m_bNewLevelSelected = { false };
	_bool							m_bOpenLoadMenu = { false };
	_bool							m_bOpenSaveMenu = { false };
	_bool							m_bWelcome = { false };

	class CGameObject* m_pSelectedObject = { nullptr };

private:
	virtual HRESULT Initialize() override;
	HRESULT Ready_Lights();
	HRESULT Ready_Layer_BackGround(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Cubes(const _wstring& strLayerTag);



public:
	static CLevel_ObjectViewer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual void Free() override;
};

NS_END