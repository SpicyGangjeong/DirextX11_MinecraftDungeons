#pragma once
#include "Engine_Define.h"

NS_BEGIN(Engine)
class CMyTools {
private:
	CMyTools() = delete;
	~CMyTools() = delete;
public:

	// RGBA --> Structure 변환
	static _float4 ColorRGB_A_HEXtoFLOAT4(_uint hexCode, _float alpha) {
		float r, g, b, a; DecodeRGBA(hexCode, r, g, b, a, false); a = alpha;
		return _float4(r, g, b, a);
	}

	// RGBA --> Structure 변환
	static _float4 ColorRGBA_HEXtoFLOAT4(_uint hexCode) {
		float r, g, b, a; DecodeRGBA(hexCode, r, g, b, a, true);
		return _float4(r, g, b, a);
	}

	// RGBA --> Structure 변환
	static _vector ColorRGB_A_HEXtoVECTOR(_uint hexCode, _float alpha) {
		float r, g, b, a; DecodeRGBA(hexCode, r, g, b, a, false); a = alpha;
		return XMVectorSet(r, g, b, a);
	}

	// RGBA --> Structure 변환
	static _vector ColorRGBA_HEXtoVECTOR(_uint hexCode) {
		float r, g, b, a; DecodeRGBA(hexCode, r, g, b, a, true);
		return XMVectorSet(r, g, b, a);
	}


	// wstring --> string 변환
	static _string ToString(const _wstring& var)
	{
		int size_needed = WideCharToMultiByte(CP_UTF8, 0, var.c_str(),
			(int)var.size(), nullptr, 0, nullptr, nullptr);

		string strTo(size_needed, 0);
		WideCharToMultiByte(CP_UTF8, 0, var.c_str(),
			(int)var.size(), &strTo[0], size_needed, nullptr, nullptr);

		return strTo;
	}

	// string --> wstring 변환
	static _wstring ToWstring(const _string& var)
	{
		int size_needed = MultiByteToWideChar(CP_UTF8, 0, var.c_str(),
			(int)var.size(), nullptr, 0);

		wstring wstrTo(size_needed, 0);
		MultiByteToWideChar(CP_UTF8, 0, var.c_str(),
			(int)var.size(), &wstrTo[0], size_needed);

		return wstrTo;
	}

	static _float Lerp_f1D(_float fA, _float fB, _float fRatio)
	{
		return fA + (fB - fA) * fRatio;
	}

	static _float InverseLerp_f1D(_float fA, _float fB, _float fValue)
	{
		if (fA == fB) return 0.0f;
		return (fValue - fA) / (fB - fA);
	}
	static void CorrectTriangleToUpHead(_float3& dotA, _float3& dotB, _float3& dotC) { // A -> B, A- >C 가 업벡터 방향으로 외적되도록 B C를 교정
		_vector vDotA = XMLoadFloat3(&dotA);
		_vector vDotB = XMLoadFloat3(&dotB);
		_vector vDotC = XMLoadFloat3(&dotC);
		_vector vCross = XMVector3Cross(vDotB - vDotA, vDotC - vDotA);
		if (0 > XMVectorGetY(vCross)) {
			swap(dotB, dotC);
		}
	}

	static _bool IntersectTri(
		const _fvector& vPos, const _fvector& vDir,
		const _fvector& vertexA, const _gvector& vertexB, const _hvector& vertexC,
		_float& t, _float& u, _float& v)
	{
		_vector edge1 = vertexB - vertexA;
		_vector edge2 = vertexC - vertexA;
		_vector ray_cross_edge2 = XMVector3Cross(vDir, edge2);
		_float det = XMVectorGetX(XMVector3Dot(edge1, ray_cross_edge2));

		if (fabsf(det) <= FLT_EPSILON) {
			return false;
		}
		_float inverseDet = 1.f / det;
		_vector tv = XMVectorSubtract(vPos, vertexA);

		u = XMVectorGetX(XMVector3Dot(tv, ray_cross_edge2)) * inverseDet;
		if (u < 0.f || u > 1.f) return false;
		_vector q = XMVector3Cross(tv, edge1);
		v = XMVectorGetX(XMVector3Dot(vDir, q)) * inverseDet;
		if (v < 0.f || u + v > 1.f) return false;
		t = XMVectorGetX(XMVector3Dot(edge2, q)) * inverseDet;

		return t >= 0.f;
	}
	static _float3 WorldToScreen(const _float3& vWorld, _fmatrix matWorld, _cmatrix matView, _cmatrix matProj, const D3D11_VIEWPORT& vp)
	{
		_vector vNDCPos = XMLoadFloat3(&vWorld);
		vNDCPos = XMVector3TransformCoord(vNDCPos, matWorld);
		vNDCPos = XMVector3TransformCoord(vNDCPos, matView);
		vNDCPos = XMVector3TransformCoord(vNDCPos, matProj);

		_float3 ndc;
		XMStoreFloat3(&ndc, vNDCPos);

		_float3 screen = {};
		screen.x = vp.TopLeftX + (ndc.x + 1.0f) * 0.5f * vp.Width;
		screen.y = vp.TopLeftY + (1.0f - ndc.y) * 0.5f * vp.Height;
		screen.z = vp.MinDepth + ndc.z * (vp.MaxDepth - vp.MinDepth);

		return screen;
	}
	static _bool ContainsString(const char* source, const char* keyword) {
		if (!source || !keyword) {
			return false;
		}
		return (strstr(source, keyword) != nullptr);
	}
	static void MatrixLerp(_float fRatio, _float4x4* pMatOrigin, _float4x4* pMatTarget, _float4x4& matOut) {
		if (0.f > fRatio) {
			fRatio = 0.f;
		}
		if (1.f < fRatio) {
			fRatio = 1.f;
		}
		_vector vTargetScale{}, vTargetRotq{}, vTargetTrans{};
		_vector vOriginScale{}, vOriginRotq{}, vOriginTrans{};
		XMMatrixDecompose(&vTargetScale, &vTargetRotq, &vTargetTrans, XMLoadFloat4x4(pMatTarget));
		XMMatrixDecompose(&vOriginScale, &vOriginRotq, &vOriginTrans, XMLoadFloat4x4(pMatOrigin));

		vTargetScale	= XMVectorLerp(vOriginScale, vTargetScale, fRatio);
		vTargetRotq		= XMQuaternionSlerp(vOriginRotq, vTargetRotq, fRatio);
		vTargetTrans	= XMVectorLerp(vOriginTrans, vTargetTrans, fRatio);

		XMStoreFloat4x4(&matOut, (XMMatrixAffineTransformation(vTargetScale, XMVectorZero(), vTargetRotq, vTargetTrans)));
	}
	// 비슷하면 1 직교하면 0 완전 반대방향일수록 -1
	static _float DirectionCompare(_vector a, _vector b)
	{
		_vector vNormalA = XMVector3Normalize(a);
		_vector vNormalB = XMVector3Normalize(b);
		return XMVectorGetX(XMVector3Dot(vNormalA, vNormalB));
	}

	static _float Saturate(_float fValue) {
		if (fValue > 1.f) {
			fValue = 1.f;
		}
		else if (fValue < 0.f) {
			fValue = 0.f;
		}
		return fValue;
	}

private:
	inline static void DecodeRGBA(_uint hex, float& r, float& g, float& b, float& a, bool hasAlpha)
	{
		if (hasAlpha) { // 0xRRGGBBAA
			r = ((hex >> 24) & 0xFF) / 255.0f;
			g = ((hex >> 16) & 0xFF) / 255.0f;
			b = ((hex >> 8) & 0xFF) / 255.0f;
			a = (hex & 0xFF) / 255.0f;
		}
		else { // 0xRRGGBB
			r = ((hex >> 16) & 0xFF) / 255.0f;
			g = ((hex >> 8) & 0xFF) / 255.0f;
			b = (hex & 0xFF) / 255.0f;
			a = 1.0f;
		}
	}
};
NS_END