#pragma once

#include "Editor_Define.h"
#include "Level.h"

NS_BEGIN(Engine)
NS_END

NS_BEGIN(Editor)
class CChunk;



class CLevel_MapViewer final : public CLevel
{
private:
	CLevel_MapViewer(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual ~CLevel_MapViewer() = default;
public:
	virtual void Update(_float fTimeDelta) override;
	virtual HRESULT Render() override;

private:
	CChunk*									m_pSelectedChunk = { nullptr };
	const _char*							m_szLevelName = "SpiderCave.json";		// Json로더에 의해 불릴 레벨 키
	map<_string, CChunk*>					m_TemplateChunk = {};					// Json 로더에 의해 불러와진 맵
	map<_uint, _uint>						m_BlocksSet = {};						// 현재 레벨에 사용된 블럭 <종류, 갯수>를 매핑
	vector<CChunk*>							m_CombinedChunk = {};					// 실제로 저장된, 저장될 맵

	
private:
	virtual HRESULT Initialize() override;
	HRESULT Ready_Layer_Camera(const _wstring& strLayerTag);
	HRESULT Ready_Layer_Lights(const _wstring& strLayerTag);
	HRESULT Render_UsedBlockID();
	void	KeyInput();
	void	Render_Welcome();

	void	Ready_Maps();															// Json 로더
	HRESULT Describe_CombinedChunk();												// 현재 저장될, 된 청크
	HRESULT Describe_SelectedChunk();												// 현재 선택된 청크

private:
	HRESULT SaveAsBinary();
	HRESULT LoadAsBinary();
public:
	static CLevel_MapViewer* Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eLevelID);
	virtual void Free() override;
};

NS_END