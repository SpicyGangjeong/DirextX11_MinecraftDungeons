#pragma once

#include "Base.h"

NS_BEGIN(Engine)

class ENGINE_DLL CChannel : public CBase
{
private:
	CChannel();
	virtual ~CChannel() = default;

#ifdef ASSIMP_IMPORT
private:
	HRESULT Initialize(const vector<class CBone*>& Bones, const aiNodeAnim* pAIChannel);
public:
	HRESULT SaveAsBinary(HANDLE hFile, DWORD& dwByte);
	static CChannel* Create(const vector<class CBone*>& Bones, const aiNodeAnim* pAIChannel);
#endif // ASSIMP_IMPORT

public:
	void Update_TransformationMatirx(const vector<class CBone*> Bones, _float fCurrentTrackPosition, _uint* pCurrentKeyFrameIndex);


private:
	HRESULT Initialize(HANDLE hFile, DWORD& dwByte);


private:
	_char	m_szName[MAX_PATH] = {};
	_int	m_iBoneIndex = { -1 };
	_uint	m_iNumKeyFrames = {};
	vector<KEYFRAME>	m_KeyFrames;

	_uint	m_iCurrentKeyFrameIndex = { 0 };
public:
	static CChannel* Create(HANDLE hFile, DWORD& dwByte);
	virtual void Free() override;
};

NS_END