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
	_int Get_BoneIndex() { return { m_iBoneIndex }; }
	void Depart_Animation();

private:
	HRESULT Initialize(HANDLE hFile, DWORD& dwByte);


private:
	_char	m_szName[MAX_PATH] = {};	// 영향을 받을 본의 이름
	_int	m_iBoneIndex = { -1 };		// 본 벡터에서 본의 인덱스
	_uint	m_iNumKeyFrames = {};		// Animation의 m_fDuration동안 이 본이 취해야할 키프레임의 갯수
	vector<KEYFRAME>	m_KeyFrames;	// 키프레임 벡터

public:
	static CChannel* Create(HANDLE hFile, DWORD& dwByte);
	virtual void Free() override;
};

NS_END