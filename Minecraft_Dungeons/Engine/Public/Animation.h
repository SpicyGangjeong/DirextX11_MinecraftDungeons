#pragma once

#include "Base.h"

NS_BEGIN(Engine)

class ENGINE_DLL CAnimation : public CBase
{
private:
	CAnimation();
	CAnimation(const CAnimation& rhs);
	virtual ~CAnimation() = default;
public:
	void Update_TransformationMatrices(const vector<class CBone*>& Bones, _float fTimeDelta);

#ifdef ASSIMP_IMPORT
private:
	HRESULT Initialize(const vector<class CBone*>& Bones, const aiAnimation* pAIAnimation);
public:
	HRESULT SaveAsBinary(HANDLE hFile, DWORD& dwByte);
	static CAnimation* Create(const vector<class CBone*>& Bones, const aiAnimation* pAnimation);
#endif // ASSIMP_IMPORT

private:
	HRESULT Initialize(HANDLE hFile, DWORD& dwByte);

private:
	_float					m_fCurrentTrackPosition = {};
	_float					m_fDuration = {};
	_float					m_fTickPerSecond = {};
	_uint					m_iNumChannels = {};
	vector<class CChannel*> m_Channels;
	vector<_uint>			m_CurrentKeyFrameIndices;

public:
	static CAnimation* Create(HANDLE hFile, DWORD& dwByte);
	CAnimation* Clone();
	virtual void Free() override;

};

NS_END