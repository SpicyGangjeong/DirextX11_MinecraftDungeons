#include "pch.h"
#include "CustomFont.h"

CCustomFont::CCustomFont(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: m_pDevice{ pDevice }
	, m_pContext{ pContext }
{
	Safe_AddRef(m_pDevice);
	Safe_AddRef(m_pContext);
}

HRESULT CCustomFont::Initialize(const _tchar* pFontFilePath)
{
	m_pBatch = new SpriteBatch(m_pContext);
	m_pFont = new SpriteFont(m_pDevice, pFontFilePath);

	return S_OK;
}

HRESULT CCustomFont::Render_Font(const _tchar* pText, const _float2& vPosition, _fvector vColor)
{
	ID3D11BlendState* pOldBS = { nullptr };
	_float BlendFactors[4] = { 0.f, 0.f, 0.f, 0.f };
	_uint iSamepleMask = 0;
	m_pContext->OMGetBlendState(&pOldBS, BlendFactors, &iSamepleMask);
	ID3D11SamplerState* pOldPSS = { nullptr };
	_uint iStartSlot{ 0 }, iNumSample{ 1 };
	m_pContext->PSGetSamplers(iStartSlot, iNumSample, &pOldPSS);
	ID3D11DepthStencilState* pOldDS = { nullptr };
	_uint iStencil = {};
	m_pContext->OMGetDepthStencilState(&pOldDS, &iStencil);
	ID3D11RasterizerState* pOldRS = { nullptr };
	m_pContext->RSGetState(&pOldRS);
	{
		m_pBatch->Begin();

		m_pFont->DrawString(m_pBatch, pText, vPosition, vColor);

		m_pBatch->End();
	}
	SAFE_RELEASE(pOldBS);	m_pContext->OMSetBlendState(pOldBS, BlendFactors, iSamepleMask);
	SAFE_RELEASE(pOldPSS);	m_pContext->PSSetSamplers(iStartSlot, iNumSample, &pOldPSS);
	SAFE_RELEASE(pOldDS);	m_pContext->OMSetDepthStencilState(pOldDS, iStencil);
	SAFE_RELEASE(pOldRS);	m_pContext->RSSetState(pOldRS);

	return S_OK;
}

CCustomFont* CCustomFont::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, const _tchar* pFontFilePath)
{
	CCustomFont* pInstance = new CCustomFont(pDevice, pContext);

	if (FAILED(pInstance->Initialize(pFontFilePath)))
	{
		MSG_BOX("Failed to Created : CCustomFont");
		Safe_Release(pInstance);
	}

	return pInstance;
}

void CCustomFont::Free()
{
	__super::Free();

	Safe_Release(m_pContext);
	Safe_Release(m_pDevice);

	Safe_Delete(m_pBatch);
	Safe_Delete(m_pFont);
}
