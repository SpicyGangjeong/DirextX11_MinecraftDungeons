#include "pch.h"
#include "Obstacle_Manager.h"

CObstacle_Manager::CObstacle_Manager()
	:CBase()
{
}

HRESULT CObstacle_Manager::Register_Region(_float2 vCurrentPos, _float vRadius)
{
	m_Obstacles.emplace_back(vCurrentPos, vRadius);
	return S_OK;      
}

HRESULT CObstacle_Manager::IsMove(_fvector vCurrentPos, _fvector vCurrentDir, _float fRadius, _vector& vCorrectDir)
{
    _vector vPos = XMVectorSelect(vCurrentPos, XMVectorZero(), XMVectorSelectControl(0, 1, 0, 1));
    _vector vDir = XMVectorSelect(vCurrentDir, XMVectorZero(), XMVectorSelectControl(0, 1, 0, 1));
    _vector vNext = vPos + vDir; // 다음지점
    _vector vResult = vDir;
    _float3 vResultPos = {};
    _bool bEncounteredSelf = { false };
    for (pair<_float2, _float>& Obstacle : m_Obstacles) // 최초순회
    { // 장애물의 x z 좌표만을 비교.y는 radius임
        _vector vObstacle = XMVectorSet(Obstacle.first.x, 0.f, Obstacle.first.y, 0.f);

        if (true != bEncounteredSelf) {
            if (FLT_EPSILON3 > fabsf(XMVectorGetX(vPos) - XMVectorGetX(vObstacle)) 
                && FLT_EPSILON3 > fabsf(XMVectorGetZ(vPos) - XMVectorGetZ(vObstacle))) {
                bEncounteredSelf = true;
                continue; // 본인인 경우 건너뛰기
            }
        }

        if (Compare(vNext, vObstacle, fRadius, Obstacle.second))// true -> 충돌, false -> 안충돌
        {
            {
                _vector vCircularNormal = XMVector3Normalize(vPos - vObstacle);  // 현재위치로 가는 벡터 ( 원의 노말 벡터 )
                _float dotProductValue = XMVectorGetX(XMVector3Dot(vDir, vCircularNormal));
                _vector vSlide = vDir - dotProductValue * vCircularNormal;
                vNext = vSlide;
            }
            {
                for (pair<_float2, _float>& otherObstacle : m_Obstacles) // 슬라이딩 벡터로 순회
                { // 장애물의 x z 좌표만을 비교.y는 radius임
                    _vector votherObstacle = XMVectorSet(otherObstacle.first.x, 0.f, otherObstacle.first.y, 0.f);

                    if (FLT_EPSILON3 > fabsf(XMVectorGetX(vPos) - XMVectorGetX(votherObstacle))
                        && FLT_EPSILON3 > fabsf(XMVectorGetZ(vPos) - XMVectorGetZ(votherObstacle))) {
                        continue; // 본인인 경우 건너뛰기
                    }

                    if (Compare(vNext + vPos, votherObstacle, fRadius, otherObstacle.second))// true -> 충돌, false -> 안충돌
                    {
                        return E_FAIL; // 슬라이딩 벡터를 타도 충돌하면 멈춤
                    }
                }
            }
            // 여기까지 왔으면
            // 슬라이딩 벡터를 타도 충돌을 안하는 상태
            vResult = vNext;  // 결과벡터 저장
            vCorrectDir = XMVector3Normalize(XMVectorSetY(vResult, XMVectorGetY(vCurrentDir))) * XMVectorGetX(XMVector3LengthSq(vDir));
            {
                XMStoreFloat3(&vResultPos, vPos + vResult);
                _float2 vTemp = { vResultPos.x, vResultPos.z };
                m_Obstacles.emplace_back(vTemp, fRadius); // dp에 기록
            }
            return S_OK;
        }
    }

    vCorrectDir = vCurrentDir;

    XMStoreFloat3(&vResultPos, vPos + vDir);
    _float2 vTemp = { vResultPos.x, vResultPos.z };
    m_Obstacles.emplace_back(vTemp, fRadius);
    return S_OK;
}


void CObstacle_Manager::Refresh_Region()
{
	m_Obstacles.clear();
}


HRESULT CObstacle_Manager::Initialize() {
	m_Obstacles.reserve(75);
	return S_OK;
}

_bool CObstacle_Manager::Compare(const _fvector& vA, const _fvector& vB, _float fRadiusA, _float fRadiusB) const
{ // y는 반지름, w는 항상 0을 가정 // true -> 충돌, false -> 안충돌

	_vector result = vA - vB;
    _float fDistance = (fRadiusA + fRadiusB) * (fRadiusA + fRadiusB);
	result = XMVectorMultiply(result, result);
	return XMVectorGetX(result) + XMVectorGetZ(result) <= fDistance;
}

CObstacle_Manager* CObstacle_Manager::Create()
{
	CObstacle_Manager* pInstance = new CObstacle_Manager();

	if (FAILED(pInstance->Initialize()))
	{
		MSG_BOX("Failed to Created : CObstacle_Manager");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}

void CObstacle_Manager::Free()
{
}
