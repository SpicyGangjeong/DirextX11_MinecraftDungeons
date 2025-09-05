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
	MODEL_DESC*						m_pDesc = {};
	_bool							m_bOpenLoadMenu = { false };
	_bool							m_bOpenSaveMenu = { false };
	_bool							m_bWelcome = { true };
	_bool							m_bSaved = { false };

	class CDummyObject* m_pSelectedObject = { nullptr };
	_string m_strPath = "../Bin/Resources/Models/Fiona/Fiona.fbx";
	_string m_strKey = "Desc_DummyObject";

private:
	virtual HRESULT Initialize() override;
	HRESULT Ready_Lights();
	HRESULT Ready_Layer_BackGround(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Cubes(const _wstring& strLayerTag);
	HRESULT Render_Welcome();
	HRESULT Render_ObjectOption();

private: // MODEL_DESC
	HRESULT Load_Model(const _char* pModelFilePath, MODEL eType, _fmatrix& PreTransformMatrix); // load_assimp
	HRESULT Load_Model(const _char* pModelFilePath); // load_binary
	HRESULT Load_Model(); // load_all_model
	HRESULT Combined_Load();
	HRESULT Save_Model(const _char* pModelFilePath);
	HRESULT Ready_Meshes(MODEL eType, const aiScene* pAIScene, _fmatrix& PreTransformMatrix);
	HRESULT Ready_Materials(const aiScene* pAIScene, const _char* pModelFilePath);
	HRESULT Ready_Animations(const aiScene* pAIScene);
	HRESULT Ready_Bones(const aiNode* pAINode, _int iParentIndex);

public:
	static CLevel_ObjectViewer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual void Free() override;
};

NS_END