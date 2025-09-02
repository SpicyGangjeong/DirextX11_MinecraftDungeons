#include "pch.h"

#include "Animation.h"
#include "Channel.h"

CAnimation::CAnimation()
{
	/*XMMatrixDecompose();*/
}

CAnimation::CAnimation(const CAnimation& rhs)
	: m_fCurrentTrackPosition{ rhs.m_fCurrentTrackPosition }
	, m_fDuration{ rhs.m_fDuration }
	, m_fTickPerSecond{ rhs.m_fTickPerSecond }
	, m_iNumChannels{ rhs.m_iNumChannels }
	, m_Channels{ rhs.m_Channels }
	, m_CurrentKeyFrameIndices{ rhs.m_CurrentKeyFrameIndices }
{
	for (auto& pChannel : m_Channels){
		SAFE_ADDREF(pChannel);
	}
}
_bool CAnimation::Update_TransformationMatrices(const vector<class CBone*>& Bones, _bool bIsLoop, _float fTimeDelta)
{
	m_fCurrentTrackPosition += m_fTickPerSecond * fTimeDelta;

	if (m_fCurrentTrackPosition >= m_fDuration) {
		m_fCurrentTrackPosition = 0.f; // 루프
		if (false == bIsLoop) {
			m_fCurrentTrackPosition = m_fDuration;
			return true;
		}
	}

	_uint iIndex = {};
	for (auto& pChannel : m_Channels) {
		pChannel->Update_TransformationMatirx(Bones, m_fCurrentTrackPosition, &m_CurrentKeyFrameIndices[iIndex++]);
	}

	return false;
}

void CAnimation::Depart_Animation()
{
	m_fCurrentTrackPosition = 0.f; // 루프

	_uint iIndex = {};
	for (auto& pChannel : m_Channels) {
		pChannel->Depart_Animation();
		m_CurrentKeyFrameIndices[iIndex] = 0.f;
		iIndex++;
	}
}

vector<_uint> CAnimation::Capture_Bones()
{
	vector<_uint> destBones;
	destBones.reserve(m_iNumChannels);
	for (_uint i = 0; i < m_iNumChannels; ++i) {
		destBones.push_back(m_Channels[i]->Get_BoneIndex());
	}
	return destBones;
}

HRESULT CAnimation::Initialize(const vector<CBone*>& Bones, const aiAnimation* pAIAnimation)
{
	m_fDuration = (_float)pAIAnimation->mDuration;
	m_fTickPerSecond = (_float)pAIAnimation->mTicksPerSecond;
	m_iNumChannels = pAIAnimation->mNumChannels;
	m_CurrentKeyFrameIndices.resize(m_iNumChannels);

	for (_uint i = 0; i < m_iNumChannels; ++i) {
		CChannel* pChannel = CChannel::Create(Bones, pAIAnimation->mChannels[i]);
		if (nullptr == pChannel) {
			return E_FAIL;
		}
		m_Channels.push_back(pChannel);
	}

	return S_OK;
}
HRESULT CAnimation::SaveAsBinary(HANDLE hFile, DWORD& dwByte) 
{
	WriteFile(hFile, &m_fDuration, sizeof(_float), &dwByte, nullptr);
	WriteFile(hFile, &m_fTickPerSecond, sizeof(_float), &dwByte, nullptr);
	WriteFile(hFile, &m_iNumChannels, sizeof(_uint), &dwByte, nullptr);

	for (_uint i = 0; i < m_iNumChannels; ++i) {
		m_Channels[i]->SaveAsBinary(hFile, dwByte);
	}
	return S_OK;
}

CAnimation* CAnimation::Create(const vector<CBone*>& Bones, const aiAnimation* pAnimation)
{
	CAnimation* pInstance = new CAnimation;
	if (FAILED(pInstance->Initialize(Bones, pAnimation))) {
		SAFE_RELEASE(pInstance);
	}
	return pInstance;
}


HRESULT CAnimation::Initialize(HANDLE hFile, DWORD& dwByte)
{
	if (!ReadFile(hFile, &m_fDuration, sizeof(_float), &dwByte, nullptr)) {
		return E_FAIL;
	}
	if (!ReadFile(hFile, &m_fTickPerSecond, sizeof(_float), &dwByte, nullptr)) {
		return E_FAIL;
	}
	if (!ReadFile(hFile, &m_iNumChannels, sizeof(_uint), &dwByte, nullptr)) {
		return E_FAIL;
	}
	m_CurrentKeyFrameIndices.resize(m_iNumChannels);
	m_Channels.reserve(m_iNumChannels);
	for (_uint i = 0; i < m_iNumChannels; ++i) {
		m_Channels.push_back(CChannel::Create(hFile, dwByte));
	}
	return S_OK;
}

CAnimation* CAnimation::Create(HANDLE hFile, DWORD& dwByte)
{
	CAnimation* pInstance = new CAnimation();

	if (FAILED(pInstance->Initialize(hFile, dwByte)))
	{
		MSG_BOX("Failed to Created : CAnimation");
		Safe_Release(pInstance);
	}

	return pInstance;
}

CAnimation* CAnimation::Clone()
{
	return new CAnimation(*this);
}

void CAnimation::Free()
{
	__super::Free();

	for (auto& pChannel : m_Channels) {
		SAFE_RELEASE(pChannel);
	}
	m_Channels.clear();

	m_CurrentKeyFrameIndices.clear();
}
;