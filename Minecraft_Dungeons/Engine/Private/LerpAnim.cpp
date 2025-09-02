#include "pch.h"
#include "LerpAnim.h"
#include "Channel.h"
#include "Bone.h"

CLerpAnim::CLerpAnim()
{
	/*XMMatrixDecompose();*/
}

_bool CLerpAnim::Update_TransformationMatrices(const vector<CBone*>& Bones, _float fTimeDelta)
{
	m_fCurrentTrackPosition += m_fTickPerSecond * fTimeDelta;

	if (m_fCurrentTrackPosition >= m_fDuration) {
		m_fCurrentTrackPosition = m_fDuration;
		return false;
	}

	_uint iIndex = {};
	for (auto& pChannel : m_Channels) {
		if (true == m_Movable[iIndex]) {
			pChannel->Update_TransformationMatirx(Bones, m_fCurrentTrackPosition, &m_CurrentKeyFrameIndices[iIndex]);
		}
		iIndex++;
	}
	return true;
}

HRESULT CLerpAnim::Initialize(_uint iNumBone, _float fDuration, _float fTickPerSecond, const vector<CBone*>& Bones)
{
	m_iNumChannels = iNumBone;
	m_fDuration = fDuration;
	m_fTickPerSecond = fTickPerSecond;
	m_CurrentKeyFrameIndices.resize(m_iNumChannels);
	m_Movable.resize(m_iNumChannels);
	m_InitialFrames.resize(m_iNumChannels);
	m_Channels.reserve(m_iNumChannels);

	for (_uint i = 0; i < m_iNumChannels; ++i) {
		CChannel* pChannel = CChannel::Create(Bones, i);
		if (nullptr == pChannel) {
			return E_FAIL;
		}
		m_Channels.push_back(pChannel);
		Bones[i]->Get_KeyFrame(m_InitialFrames[i]);
	}
	return S_OK;
}
void CLerpAnim::Begin(const vector<class CBone*>& Bones, vector<LERPDESC>& StartFrames, vector<LERPDESC>& EndFrames, _float fDuration)
{
	{ // √ ±‚»≠
		m_fDuration = fDuration;
		//KEYFRAME kf = {
		//	{ 1.f, 1.f, 1.f },
		//	{ 0.f, 0.f, 0.f, 1.f },
		//	{ 0.f, 0.f, 0.f},
		//	m_fDuration };
		fill(m_Movable.begin(), m_Movable.end(), false);
		for (_uint i = 0; i < m_iNumChannels; ++i) {
			memcpy_s(m_Channels[i]->Get_Frame(1), sizeof(KEYFRAME), &m_InitialFrames[i], sizeof(KEYFRAME));
		}
		m_fCurrentTrackPosition = 0.f;
		fill(m_CurrentKeyFrameIndices.begin(), m_CurrentKeyFrameIndices.end(), 0);
	}
	{
		for (int i = 0; i < EndFrames.size(); ++i) {
			_int iIndex = EndFrames[i].iSlot;
			EndFrames[i].tagKeyFrame.fTrackPosition = m_fDuration;
			memcpy_s(m_Channels[iIndex]->Get_Frame(1), sizeof(KEYFRAME), &EndFrames[i].tagKeyFrame, sizeof(KEYFRAME));
		}
		for (_uint i = 0; i < StartFrames.size(); ++i) {
			_int iIndex = StartFrames[i].iSlot;
			m_Movable[iIndex] = true;
			memcpy_s(m_Channels[iIndex]->Get_Frame(0), sizeof(KEYFRAME), &StartFrames[i].tagKeyFrame, sizeof(KEYFRAME));
		}
	}

}
CLerpAnim* CLerpAnim::Create(_uint iNumBone, _float fDuration, _float fTickPerSecond, const vector<CBone*>& Bones)
{
	CLerpAnim* pInstance = new CLerpAnim;
	if (FAILED(pInstance->Initialize(iNumBone, fDuration, fTickPerSecond, Bones))) {
		SAFE_RELEASE(pInstance);
	}
	return pInstance;
}

void CLerpAnim::Free()
{
	__super::Free();

	for (auto& pChannel : m_Channels) {
		SAFE_RELEASE(pChannel);
	}
	m_Channels.clear();

	m_CurrentKeyFrameIndices.clear();
}
;