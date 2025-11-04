#include "pch.h"
#include "Loader.h"
#include "Terrain.h"
#include "Chunk_Terrain.h"
#include "DebugCamera.h"
#include "GameInstance.h"
#include "MainApp.h"
#include "Marker.h"
#include "TriggerBox.h"
#include "Chunk.h"
#include "Chunk_Block.h"
#include "DummyCube.h"
#include "DummyObject.h"
#include "Chunk_Boundary.h"
#include "EffectDummyObject.h"
#include "EffectGroup_ShadowTrap.h"
#include "EffectGroup_GlowingBrand.h"
#include "EffectGroup_Nightmare.h"
#include "EffectGroup_RageSpear.h"
#include "EffectGroup_Eclipse_Cadenza.h"
#include "EffectGroup_SilentSmasher.h"
#include "EffectGroup_ShadowDot.h"
#include "EffectGroup_DanceofFury.h"
#include "EffectGroup_Valtan_Spin.h"
#include "EffectGroup_Valtan_StrikeField.h"
#include "EffectGroup_Explosion.h"
#include "EffectGroup_Portal.h"
#include "EffectGroup_ReviveZone.h"
#include "EffectGroup_Valtan_HammerFall.h"
#include "EffectGroup_Valtan_AttSpin.h"
#include "EffectGroup_Razer.h"
#include "ParticleDummyObject.h"
#include "EffectParts.h"
#include "ParticlePart.h"
#include "NaviDot.h"
#include "InfoInstance.h"
#include "EffectGroup_Flamed.h"
#include "EffectGroup_Healed.h"
#include "EffectGroup_FireBlock.h"
#include "EffectGroup_MobSpawner_Spark.h"
#include "EffectGroup_Player_Attacked.h"
#include "EffectGroup_Skeleton_Attacked.h"
#include "EffectGroup_Valtan_BackBoneGas.h"
#include "EffectGroup_Zombie_Attacked.h"
#include "EffectGroup_Valtan_FirePillar.h"


CLoader::CLoader(ID3D11Device* pDevice, ID3D11DeviceContext* pContext)
	: m_pDevice{ pDevice }
	, m_pContext{ pContext }
	, m_pGameInstance{ CGameInstance::GetInstance() }
{
	SAFE_ADDREF(m_pGameInstance);
	SAFE_ADDREF(m_pDevice);
	SAFE_ADDREF(m_pContext);
}

unsigned int APIENTRY LoadingMain(void* pArg)
{
	CLoader* pLoader = static_cast<CLoader*>(pArg);

	if (FAILED(pLoader->Loading())) {
		assert(false);
		return 1;
	}

	return 0;
}

HRESULT CLoader::Initialize(LEVEL eNextLevelID)
{
	m_eNextLevelID = eNextLevelID;

	InitializeCriticalSection(&m_CriticalSection);

	m_hThread = (HANDLE)_beginthreadex(nullptr, 0, LoadingMain, this, 0, nullptr);
	if (0 == m_hThread)
		return E_FAIL;

	return S_OK;
}

HRESULT CLoader::Loading()
{

	if (FAILED(CoInitializeEx(nullptr, 0))) {
		return E_FAIL;
	}

	EnterCriticalSection(&m_CriticalSection);

	HRESULT		hr = {};

	switch (m_eNextLevelID)
	{
	case LEVEL::LOGO:
		hr = Loading_For_Logo();
		break;
	case LEVEL::MAP:
		hr = Loading_For_MapViewer();
		break;
	case LEVEL::OBJECT:
		hr = Loading_For_ObjectViewer();
		break;
	case LEVEL::COMBINED:
		hr = Loading_For_CombinedViewer();
		break;
	case LEVEL::EFFECT:
		hr = Loading_For_Effect();
		break;
	case LEVEL::SKIllSTUDIO:
		hr = Loading_For_SkillStudio();
		break;
	case LEVEL::PARTICLE:
		hr = Loading_For_Particle();
		break;
	}

	LeaveCriticalSection(&m_CriticalSection);

	if (FAILED(hr))
		return E_FAIL;

	return S_OK;
}

void CLoader::Output()
{
	SetWindowText(g_hWnd, m_strMessage.c_str());
}

HRESULT CLoader::Loading_For_Logo()
{
	m_strMessage = TEXT("텍스쳐를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/CubeArray.dds"), TEXT("Cube"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/Dot%d.dds"), TEXT("Dot"), 2))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/Terrain.dds"), TEXT("Terrain"), 1))) {
		return E_FAIL;
	}

	m_strMessage = TEXT("모델를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("셰이더를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Load_Shader_Effects(TEXT("../Bin/Resources/ShaderFiles/Shader_VtxNorTex.hlsl"),
		FX_NORTEX, VTXNORTEX::Elements, VTXNORTEX::iNumElements))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Shader_Effects(TEXT("../Bin/Resources/ShaderFiles/Shader_VtxMesh.hlsl"),
		FX_MESH, VTXMESH::Elements, VTXMESH::iNumElements))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Shader_Effects(TEXT("../Bin/Resources/ShaderFiles/Shader_VtxAnimMesh.hlsl"),
		FX_ANIMMESH, VTXANIMMESH::Elements, VTXANIMMESH::iNumElements))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Shader_Effects(TEXT("../Bin/Resources/ShaderFiles/Shader_Cell.hlsl"), 
		FX_CELL, VTXPOS::Elements, VTXPOS::iNumElements))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Shader_Effects(TEXT("../Bin/Resources/ShaderFiles/Shader_VtxPointParticle.hlsl"), 
		FX_PARTICLE, VTX_POS_INSTANCE_PARTICLE::Elements, VTX_POS_INSTANCE_PARTICLE::iNumElements))) {
		return E_FAIL;
	}

	D3D11_INPUT_ELEMENT_DESC CombinedDesc[VTXBLOCK::iNumElements + tagCHUNKBLOCK::iNumElements];
	memcpy(CombinedDesc, VTXBLOCK::Elements, sizeof(VTXBLOCK::Elements));
	memcpy(CombinedDesc + VTXBLOCK::iNumElements, tagCHUNKBLOCK::Elements, sizeof(tagCHUNKBLOCK::Elements));

	if (FAILED(m_pGameInstance->Load_Shader_Effects(TEXT("../Bin/Resources/ShaderFiles/Shader_VtxCube.hlsl"),
		FX_CUBEMESH, CombinedDesc, VTXBLOCK::iNumElements + tagCHUNKBLOCK::iNumElements))) {
		return E_FAIL;
	}

	m_strMessage = TEXT("객체원형를(을) 로딩 중 입니다.");
	/* For.Prototype_GameObject_Terrain */
	if (FAILED(m_pGameInstance->Add_Prototype<CTerrain>(g_iStaticLevel, CTerrain::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CDebugCamera>(g_iStaticLevel, CDebugCamera::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("로딩이 완료되었습니다..");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_MapViewer()
{
	m_strMessage = TEXT("텍스쳐를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("모델를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Player/Player.bin", TEXT("Desc_Player")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/AssassinArmor/AssassinArmor.bin", TEXT("Desc_AssassinArmor")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Fiona/Fiona.bin", TEXT("Desc_Fiona")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Box/Box.bin", TEXT("Desc_Box")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Coral_Blue/Coral_Blue.bin", TEXT("Desc_Coral_Blue")))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("셰이더를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("객체원형를(을) 로딩 중 입니다.");
	if (FAILED(m_pGameInstance->Add_Prototype<CChunk>(g_iStaticLevel, CChunk::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CChunk_Block>(g_iStaticLevel, CChunk_Block::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CChunk_Terrain>(g_iStaticLevel, CChunk_Terrain::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CChunk_Boundary>(g_iStaticLevel, CChunk_Boundary::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("로딩이 완료되었습니다..");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_ObjectViewer()
{
	m_strMessage = TEXT("텍스쳐를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("모델를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Box/Box.bin", TEXT("Desc_Box")))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("셰이더를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("객체원형를(을) 로딩 중 입니다.");
	if (FAILED(m_pGameInstance->Add_Prototype<CDummyObject>(g_iStaticLevel, CDummyObject::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CDummyCube>(g_iStaticLevel, CDummyCube::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("로딩이 완료되었습니다..");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_CombinedViewer()
{
	m_strMessage = TEXT("텍스쳐를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("모델를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Player/Player.bin", TEXT("Desc_Player")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/AssassinArmor/AssassinArmor.bin", TEXT("Desc_AssassinArmor")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Fiona/Fiona.bin", TEXT("Desc_Fiona")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Box/Box.bin", TEXT("Desc_Box")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/VIAPET/VIAPET.fbx", TEXT("Desc_VIAPET")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Coral_Blue/Coral_Blue.bin", TEXT("Desc_Coral_Blue")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Chess_Rook_Statue/Chess_Rook_Statue.bin", TEXT("Desc_Chess_Rook_Statue")))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("셰이더를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("객체원형를(을) 로딩 중 입니다.");
	if (FAILED(m_pGameInstance->Add_Prototype<CChunk>(g_iStaticLevel, CChunk::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CChunk_Block>(g_iStaticLevel, CChunk_Block::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CChunk_Terrain>(g_iStaticLevel, CChunk_Terrain::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CChunk_Boundary>(g_iStaticLevel, CChunk_Boundary::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CMarker>(g_iStaticLevel, CMarker::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CTriggerBox>(g_iStaticLevel, CTriggerBox::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CNaviDot>(g_iStaticLevel, CNaviDot::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("로딩이 완료되었습니다..");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_Effect()
{
	m_strMessage = TEXT("텍스쳐를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PATH,
		TEXT("../Bin/Resources/Effect/Diffuse/"), TEXT("Diffuse"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PATH,
		TEXT("../Bin/Resources/Effect/Masking/"), TEXT("Masking"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PATH,
		TEXT("../Bin/Resources/Effect/Clipping/"), TEXT("Clipping"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_FileNames(TEXT("Clipping"), "../Bin/Resources/Effect/Clipping/"))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_FileNames(TEXT("Diffuse"), "../Bin/Resources/Effect/Diffuse/"))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_FileNames(TEXT("Masking"), "../Bin/Resources/Effect/Masking/"))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("모델를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Box/Box.bin", TEXT("Desc_Box")))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("셰이더를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("객체원형를(을) 로딩 중 입니다.");
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectDummyObject>(g_iStaticLevel, CEffectDummyObject::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CDummyCube>(g_iStaticLevel, CDummyCube::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("로딩이 완료되었습니다..");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_SkillStudio()
{
	m_strMessage = TEXT("텍스쳐를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PATH,
		TEXT("../Bin/Resources/Effect/Diffuse/"), TEXT("Diffuse"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PATH,
		TEXT("../Bin/Resources/Effect/Masking/"), TEXT("Masking"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PATH,
		TEXT("../Bin/Resources/Effect/Clipping/"), TEXT("Clipping"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PATH,
		TEXT("../Bin/Resources/Effect/Disolving/"), TEXT("Disolving"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_FileNames(TEXT("Clipping"), "../Bin/Resources/Effect/Clipping/"))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_FileNames(TEXT("Diffuse"), "../Bin/Resources/Effect/Diffuse/"))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_FileNames(TEXT("Masking"), "../Bin/Resources/Effect/Masking/"))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_FileNames(TEXT("Disolving"), "../Bin/Resources/Effect/Disolving/"))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("모델를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Box/Box.bin", TEXT("Desc_Box")))) {
		return E_FAIL;
	}

	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/FireMesh/SM_FireBlock.fbx", TEXT("Desc_FireBlock")))) {
		return E_FAIL;
	}

	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/FireMesh/SM_FireBlockDeluxe.fbx", TEXT("Desc_FireBlock_Delexe")))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("셰이더를(을) 로딩 중 입니다.");
	m_strMessage = TEXT("이펙트를(을) 로딩 중 입니다.");
	{
		CInfoInstance* pInstance = CInfoInstance::GetInstance();
		for (int i = 0; i < EFFECT_VARIATION; ++i) {
			_string strFileName = pInstance->m_szEffectElementsPath + _string(pInstance->m_szEffectVariation[i]) + ".efx";
			if (FAILED(m_pGameInstance->Load_GamePlay_Effect(strFileName.c_str(), CMyTools::ToWstring(pInstance->m_szEffectVariation[i])))) {
				return E_FAIL;
			}
		}
	}
	{
		CInfoInstance* pInstance = CInfoInstance::GetInstance();
		for (int i = 0; i < PARTICLE_VARIATION; ++i) {
			_string strFileName = pInstance->m_szParticleElementsPath + _string(pInstance->m_szParticleVariation[i]) + ".ptc";
			if (FAILED(m_pGameInstance->Load_Particle(strFileName.c_str(), CMyTools::ToWstring(pInstance->m_szParticleVariation[i])))) {
				return E_FAIL;
			}
		}
	}
	
	m_strMessage = TEXT("객체원형를(을) 로딩 중 입니다.");
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_ShadowTrap>(g_iStaticLevel, CEffectGroup_ShadowTrap::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_GlowingBrand>(g_iStaticLevel, CEffectGroup_GlowingBrand::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Valtan_Spin>(g_iStaticLevel, CEffectGroup_Valtan_Spin::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Valtan_StrikeField>(g_iStaticLevel, CEffectGroup_Valtan_StrikeField::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Explosion>(g_iStaticLevel, CEffectGroup_Explosion::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Nightmare>(g_iStaticLevel, CEffectGroup_Nightmare::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_DanceofFury>(g_iStaticLevel, CEffectGroup_DanceofFury::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_RageSpear>(g_iStaticLevel, CEffectGroup_RageSpear::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Eclipse_Cadenza>(g_iStaticLevel, CEffectGroup_Eclipse_Cadenza::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_SilentSmasher>(g_iStaticLevel, CEffectGroup_SilentSmasher::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_ShadowDot>(g_iStaticLevel, CEffectGroup_ShadowDot::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Portal>(g_iStaticLevel, CEffectGroup_Portal::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_ReviveZone>(g_iStaticLevel, CEffectGroup_ReviveZone::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Valtan_HammerFall>(g_iStaticLevel, CEffectGroup_Valtan_HammerFall::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Razer>(g_iStaticLevel, CEffectGroup_Razer::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Flamed>(g_iStaticLevel, CEffectGroup_Flamed::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Healed>(g_iStaticLevel, CEffectGroup_Healed::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_MobSpawner_Spark>(g_iStaticLevel, CEffectGroup_MobSpawner_Spark::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Zombie_Attacked>(g_iStaticLevel, CEffectGroup_Zombie_Attacked::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Skeleton_Attacked>(g_iStaticLevel, CEffectGroup_Skeleton_Attacked::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Valtan_BackBoneGas>(g_iStaticLevel, CEffectGroup_Valtan_BackBoneGas::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Player_Attacked>(g_iStaticLevel, CEffectGroup_Player_Attacked::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Valtan_AttSpin>(g_iStaticLevel, CEffectGroup_Valtan_AttSpin::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Valtan_FirePillar>(g_iStaticLevel, CEffectGroup_Valtan_FirePillar::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_FireBlock>(g_iStaticLevel, CEffectGroup_FireBlock::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectParts>(g_iStaticLevel, CEffectParts::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CParticlePart>(g_iStaticLevel, CParticlePart::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CDummyCube>(g_iStaticLevel, CDummyCube::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("로딩이 완료되었습니다..");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_Particle()
{
	m_strMessage = TEXT("텍스쳐를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PATH,
		TEXT("../Bin/Resources/Effect/Particle/Sprite/Diffuse/"), TEXT("Paricle_Sprites_Diffuses"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PATH,
		TEXT("../Bin/Resources/Effect/Particle/Sprite/Mask/"), TEXT("Paricle_Sprites_Maskings"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::PATH,
		TEXT("../Bin/Resources/Effect/Particle/Sprite/Disolve/"), TEXT("Paricle_Sprites_Disolving"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_FileNames(TEXT("Paricle_Sprites_Diffuses"), "../Bin/Resources/Effect/Particle/Sprite/Diffuse/"))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_FileNames(TEXT("Paricle_Sprites_Maskings"), "../Bin/Resources/Effect/Particle/Sprite/Mask/"))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_FileNames(TEXT("Paricle_Sprites_Disolving"), "../Bin/Resources/Effect/Particle/Sprite/Disolve/"))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("모델를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Box/Box.bin", TEXT("Desc_Box")))) {
		return E_FAIL;
	}

	m_strMessage = TEXT("셰이더를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("셰이더를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("객체원형를(을) 로딩 중 입니다.");
	if (FAILED(m_pGameInstance->Add_Prototype<CDummyCube>(g_iStaticLevel, CDummyCube::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CParticleDummyObject>(g_iStaticLevel, CParticleDummyObject::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("로딩이 완료되었습니다..");

	m_isFinished = true;

	return S_OK;
}

CLoader* CLoader::Create(ID3D11Device* pDevice, ID3D11DeviceContext* pContext, LEVEL eNextLevelID)
{
	CLoader* pInstance = new CLoader(pDevice, pContext);

	if (FAILED(pInstance->Initialize(eNextLevelID)))
	{
		MSG_BOX("Failed to Created : CLoader");
		SAFE_RELEASE(pInstance);
	}

	return pInstance;
}


void CLoader::Free()
{
	__super::Free();

	WaitForSingleObject(m_hThread, INFINITE);

	CloseHandle(m_hThread);

	DeleteCriticalSection(&m_CriticalSection);

	SAFE_RELEASE(m_pGameInstance);
	SAFE_RELEASE(m_pDevice);
	SAFE_RELEASE(m_pContext);
}
