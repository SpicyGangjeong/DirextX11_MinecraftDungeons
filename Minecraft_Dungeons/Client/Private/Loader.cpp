#include "pch.h"
#include "Loader.h"
#include "Level_GamePlay.h"
#include "Level_Woods.h"
#include "LogoCanvas.h"
#include "LogoPannel.h"
#include "InventoryPannel.h"
#include "InventoryHeader.h"
#include "InventorySlotContainer.h"
#include "InventorySlot.h"
#include "VerticalButton.h"
#include "VerticalSlider.h"
#include "SkyBox.h"
#include "Terrain.h"
#include "DebugCamera.h"
#include "SkillSlot.h"
#include "HotBarPannel.h"
#include "ValtanHPPannel.h"
#include "PlayerHpBarPannel.h"
#include "IdentityPannel.h"
#include "IdentityProgressBar.h"
#include "GamePlayCanvas.h"
#include "HPProgressBar.h"
#include "SteveSkillPannel.h"
#include "ReaperSkillPannel.h"
#include "SkillPannelCover.h"
#include "SkillIndicator.h"
#include "GameInstance.h"
#include "InfoInstance.h"
#include "MainApp.h"
#include "Chunk.h"
#include "FSMPart.h"
#include "Chunk_Block.h"
#include "Player.h"
#include "Body_Reaper.h"
#include "Body_CapturePart.h"
#include "Body_Steve.h"
#include "Weapon_Steve.h"
#include "Weapon_Reaper.h"
#include "Weapon_Bow.h"
#include "Weapon_Valtan.h"
#include "Camera_Gaze.h"
#include "RedStoneMonstrosity.h"
#include "Body_RedStoneMonstrosity.h"
#include "Valtan.h"
#include "Body_Valtan.h"
#include "Skeleton.h"
#include "Body_Skeleton.h"
#include "Zombie.h"
#include "Body_Zombie.h"
#include "MobSpawner.h"
#include "Body_Spawner.h"
#include "Marker.h"
#include "HitBox.h"
#include "Portal.h"
#include "FontObject_Damage.h"
#include "FontObject_UI.h"
#include "TriggerBox.h"
#include "HPBoard.h"
#include "Arrow.h"
#include "CamPosition_Player.h"
#include "CamPosition_Arm.h"
#include "CamPosition_Hangger.h"
#include "FixedCamera_Container.h"
#include "Level_Final.h"
#include "TNT.h"
#include "DropItem.h"
#include "CamPosition_Cinematic.h"
#include "ShadowClone.h"
#include "CamPosition_Valtan.h"
#include "ValtanNamePannel.h"
#include "EffectParts.h"
#include "EffectGroup_ShadowTrap.h"
#include "State_Player_Drink.h"
#include "EffectGroup_GlowingBrand.h"
#include "EffectGroup_Nightmare.h"
#include "EffectGroup_RageSpear.h"
#include "EffectGroup_Eclipse_Cadenza.h"
#include "EffectGroup_SilentSmasher.h"
#include "EffectGroup_ShadowDot.h"
#include "EffectGroup_DanceofFury.h"
#include "EffectGroup_Portal.h"
#include "EffectGroup_ReviveZone.h"
#include "EffectGroup_Valtan_Spin.h"
#include "EffectGroup_Valtan_StrikeField.h"
#include "EffectGroup_Valtan_HammerFall.h"
#include "EffectGroup_Flamed.h"
#include "EffectGroup_TNT.h"
#include "EffectGroup_Healed.h"
#include "EffectGroup_MobSpawner_Spark.h"
#include "EffectGroup_Player_Attacked.h"
#include "EffectGroup_Valtan_BackBoneGas.h"
#include "EffectGroup_Skeleton_Attacked.h"
#include "EffectGroup_Zombie_Attacked.h"
#include "EffectGroup_Valtan_FirePillar.h"
#include "ParticlePart.h"
#include "BuffPart.h"
#include "Attack_TrailObject.h"
#include "FirePillar.h"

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
	case LEVEL::GAMEPLAY:
		hr = Loading_For_GamePlay();
		break;
	case LEVEL::WOODS:
		hr = Loading_For_Woods();
		break;
	case LEVEL::FINAL:
		hr = Loading_For_FINAL();
		break;
	case LEVEL::RESTART:
		hr = Loading_For_Restart();
		break;
	default:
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

	m_strMessage = TEXT("사운드를(을) 로딩 중 입니다.");
	if (FAILED(Loading_For_Sounds())) {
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
	if (FAILED(m_pGameInstance->Add_Prototype<CLogoPannel>(g_iStaticLevel, CLogoPannel::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CLogoCanvas>(g_iStaticLevel, CLogoCanvas::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CDebugCamera>(g_iStaticLevel, CDebugCamera::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CHotBarPannel>(g_iStaticLevel, CHotBarPannel::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CInventoryPannel>(g_iStaticLevel, CInventoryPannel::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CInventoryHeader>(g_iStaticLevel, CInventoryHeader::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CInventorySlotContainer>(g_iStaticLevel, CInventorySlotContainer::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CVerticalButton>(g_iStaticLevel, CVerticalButton::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CVerticalSlider>(g_iStaticLevel, CVerticalSlider::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CInventorySlot>(g_iStaticLevel, CInventorySlot::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CPlayerHpBarPannel>(g_iStaticLevel, CPlayerHpBarPannel::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CValtanNamePannel>(g_iStaticLevel, CValtanNamePannel::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CHPProgressBar>(g_iStaticLevel, CHPProgressBar::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CIdentityPannel>(g_iStaticLevel, CIdentityPannel::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CIdentityProgressBar>(g_iStaticLevel, CIdentityProgressBar::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CGamePlayCanvas>(g_iStaticLevel, CGamePlayCanvas::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CSteveSkillPannel>(g_iStaticLevel, CSteveSkillPannel::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CReaperSkillPannel>(g_iStaticLevel, CReaperSkillPannel::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CSkillPannelCover>(g_iStaticLevel, CSkillPannelCover::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CSkillSlot>(g_iStaticLevel, CSkillSlot::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CSkillIndicator>(g_iStaticLevel, CSkillIndicator::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CPortal>(g_iStaticLevel, CPortal::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CCamPosition_Valtan>(g_iStaticLevel, CCamPosition_Valtan::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}

	m_strMessage = TEXT("로딩이 완료되었습니다..");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_GamePlay()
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
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/CubeArray.dds"), TEXT("Cube"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/HUD/hotbarBackground0.dds"), TEXT("hotbarBackground"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/skybox%d.png"), TEXT("SkyBox"), 2))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/HUD/ReaperHUD/ReaperIdentittyBar%d.png"), TEXT("IdentityReaperBar"), 3))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/HUD/ReaperHUD/Anim/IdentityReaperFog_%d.png"), TEXT("IdentityReaperFog"), 2))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/Trail/FX_Trail_%d.png"), TEXT("Trail"), 20))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/HUD/ReaperHUD/Anim/IdentityReaperHead.png"), TEXT("IdentityReaperHead"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/HUD/ReaperHUD/Anim/IdentityReaperExtra_%d.png"), TEXT("IdentityReaperExtra"), 5))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/HUD/heart_frame.dds"), TEXT("heart_frame"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/HUD/Healthbar/Health%d.png"), TEXT("HealthBar"), 6))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/HUD/Healthbar/boss_skull.png"), TEXT("boss_skull"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/HUD/filled_heart.png"), TEXT("filled_heart"), 1))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/HUD/SkillSlot/SkillSlot%d.dds"), TEXT("SkillSlot"), 4))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/HUD/Skill/SKill%d.dds"), TEXT("Skill"), 32))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/HUD/SkillSlot/SkillSide%d.dds"), TEXT("SkillSide"), 2))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/Inventory/Inventory%d.png"), TEXT("Inventory"), 3))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/Misc/Scroll%d.png"), TEXT("Scroll"), 4))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Texture(TEXTURE::STREAM,
		TEXT("../Bin/Resources/Textures/Item/Item%d.dds"), TEXT("Item"),95))) {
		return E_FAIL;
	}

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
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/VIAPET/VIAPET.bin", TEXT("Desc_VIAPET")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Reaper/Reaper.bin", TEXT("Desc_Reaper")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Coral_Blue/Coral_Blue.bin", TEXT("Desc_Coral_Blue")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/RedStoneMonstrosity/RedStoneMonstrosity.bin", TEXT("Desc_RedStoneMonstosity")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Dagger/dagger.bin", TEXT("Desc_Dagger")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Reaper_Dagger/Reaper_Dagger.bin", TEXT("Desc_Reaper_Dagger")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Valtan_Weapon/Valtan_Weapon.bin", TEXT("Desc_Valtan_Weapon")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/TNTBox/TNTBox.bin", TEXT("Desc_TNTBox")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Bat/Bat.bin", TEXT("Desc_Bat")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Skeleton/Skeleton.bin", TEXT("Desc_Skeleton")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Bow/Bow.bin", TEXT("Desc_Bow")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Zombie/Zombie.bin", TEXT("Desc_Zombie")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Valtan/Valtan.bin", TEXT("Desc_Valtan")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Arrow/Arrow.bin", TEXT("Desc_Arrow")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/Emerald/Emerald.bin", TEXT("Desc_Emerald")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/MobSpawner/MobSpawner.bin", TEXT("Desc_MobSpawner")))) {
		return E_FAIL;
	}	
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/SkySphere/fm_d_sphere_001.bin", TEXT("Desc_Sky")))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Load_Model_Desc("../Bin/Resources/Models/FirePillar/FirePillar.bin", TEXT("Desc_FirePillar")))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("셰이더를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Load_Shader_Effects(TEXT("../Bin/Resources/ShaderFiles/Shader_Cell.hlsl"),
		FX_CELL, VTXPOS::Elements, VTXPOS::iNumElements))) {
		return E_FAIL;
	}

	m_strMessage = TEXT("이펙트를(을) 로딩 중 입니다.");
	for (int i = 0; i < EFFECT_VARIATION; ++i) {
		_string strFileName = "../Bin/Resources/Effect/Elements/" + _string(CInfoInstance::GetInstance()->m_szEffectVariation[i]) + ".efx";
		if (FAILED(m_pGameInstance->Load_GamePlay_Effect(strFileName.c_str(), CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szEffectVariation[i])))) {
			return E_FAIL;
		}
	}
	for (int i = 0; i < PARTICLE_VARIATION; ++i) {
		_string strFileName = "../Bin/Resources/Effect/Particle/Elements/" + _string(CInfoInstance::GetInstance()->m_szParticleVariation[i]) + ".ptc";
		if (FAILED(m_pGameInstance->Load_Particle(strFileName.c_str(), CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szParticleVariation[i])))) {
			return E_FAIL;
		}
	}
	m_strMessage = TEXT("객체원형를(을) 로딩 중 입니다.");

	if (FAILED(m_pGameInstance->Add_Prototype<CFSMPart>(g_iStaticLevel, CFSMPart::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CBuffPart>(g_iStaticLevel, CBuffPart::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CAttack_TrailObject>(g_iStaticLevel, CAttack_TrailObject::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CCamera_Gaze>(g_iStaticLevel, CCamera_Gaze::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CTerrain>(g_iStaticLevel, CTerrain::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CBody_Reaper>(g_iStaticLevel, CBody_Reaper::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CBody_Steve>(g_iStaticLevel, CBody_Steve::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CBody_CapturePart>(g_iStaticLevel, CBody_CapturePart::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CWeapon_Steve>(g_iStaticLevel, CWeapon_Steve::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CWeapon_Reaper>(g_iStaticLevel, CWeapon_Reaper::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CWeapon_Valtan>(g_iStaticLevel, CWeapon_Valtan::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CWeapon_Bow>(g_iStaticLevel, CWeapon_Bow::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CRedStoneMonstrosity>(g_iStaticLevel, CRedStoneMonstrosity::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CBody_RedStoneMonstrosity>(g_iStaticLevel, CBody_RedStoneMonstrosity::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CValtan>(g_iStaticLevel, CValtan::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CBody_Valtan>(g_iStaticLevel, CBody_Valtan::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CSkeleton>(g_iStaticLevel, CSkeleton::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CBody_Skeleton>(g_iStaticLevel, CBody_Skeleton::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CZombie>(g_iStaticLevel, CZombie::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CBody_Zombie>(g_iStaticLevel, CBody_Zombie::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CPlayer>(g_iStaticLevel, CPlayer::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CChunk>(g_iStaticLevel, CChunk::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CChunk_Block>(g_iStaticLevel, CChunk_Block::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CHitBox>(g_iStaticLevel, CHitBox::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CTriggerBox>(g_iStaticLevel, CTriggerBox::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CFontObject_Damage>(g_iStaticLevel, CFontObject_Damage::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CFontObject_UI>(g_iStaticLevel, CFontObject_UI::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CHPBoard>(g_iStaticLevel, CHPBoard::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CValtanHPPannel>(g_iStaticLevel, CValtanHPPannel::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CArrow>(g_iStaticLevel, CArrow::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CCamPosition_Player>(g_iStaticLevel, CCamPosition_Player::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CCamPosition_Arm>(g_iStaticLevel, CCamPosition_Arm::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CCamPosition_Hangger>(g_iStaticLevel, CCamPosition_Hangger::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CCamPosition_Cinematic>(g_iStaticLevel, CCamPosition_Cinematic::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CFixedCamera_Container>(g_iStaticLevel, CFixedCamera_Container::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CTNT>(g_iStaticLevel, CTNT::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CDropItem>(g_iStaticLevel, CDropItem::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CMobSpawner>(g_iStaticLevel, CMobSpawner::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CBody_Spawner>(g_iStaticLevel, CBody_Spawner::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CShadowClone>(g_iStaticLevel, CShadowClone::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CSkyBox>(g_iStaticLevel, CSkyBox::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CFirePillar>(g_iStaticLevel, CFirePillar::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_ShadowTrap>(g_iStaticLevel, CEffectGroup_ShadowTrap::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_GlowingBrand>(g_iStaticLevel, CEffectGroup_GlowingBrand::Create(m_pDevice, m_pContext)))) {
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
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Valtan_Spin>(g_iStaticLevel, CEffectGroup_Valtan_Spin::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Valtan_StrikeField>(g_iStaticLevel, CEffectGroup_Valtan_StrikeField::Create(m_pDevice, m_pContext)))) {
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
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Valtan_FirePillar>(g_iStaticLevel, CEffectGroup_Valtan_FirePillar::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Zombie_Attacked>(g_iStaticLevel, CEffectGroup_Zombie_Attacked::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_TNT>(g_iStaticLevel, CEffectGroup_TNT::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Skeleton_Attacked>(g_iStaticLevel, CEffectGroup_Skeleton_Attacked::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Player_Attacked>(g_iStaticLevel, CEffectGroup_Player_Attacked::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectGroup_Valtan_BackBoneGas>(g_iStaticLevel, CEffectGroup_Valtan_BackBoneGas::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CEffectParts>(g_iStaticLevel, CEffectParts::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	if (FAILED(m_pGameInstance->Add_Prototype<CParticlePart>(g_iStaticLevel, CParticlePart::Create(m_pDevice, m_pContext)))) {
		return E_FAIL;
	}
	m_strMessage = TEXT("정보를 불러오는 중입니다.");
	
	CMainApp::Initialize_Information(m_pDevice, m_pContext);

	_string temp = CInfoInstance::GetInstance()->m_szMapPath;
	temp.append(CInfoInstance::GetInstance()->m_szMapName[ENUM_CLASS(m_eNextLevelID)]);
	temp.append(".cel");
	if (FAILED(m_pGameInstance->Load_Cells(CMyTools::ToWstring(temp).c_str(), CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szMapName[ENUM_CLASS(m_eNextLevelID)])))) {
		return E_FAIL;
	}

	if (FAILED(LoadMapInfoAsBianary())) {
		return E_FAIL;
	}

	m_strMessage = TEXT("로딩이 완료되었습니다..");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_Woods()
{
	m_strMessage = TEXT("텍스쳐를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("모델를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("셰이더를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("객체원형를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("정보를 불러오는 중입니다.");
	
	CInfoInstance::GetInstance()->Change_Level(m_eNextLevelID);

	_string temp = CInfoInstance::GetInstance()->m_szMapPath;
	temp.append(CInfoInstance::GetInstance()->m_szMapName[ENUM_CLASS(m_eNextLevelID)]);
	temp.append(".cel");
	HRESULT hr = {};
	hr = m_pGameInstance->Load_Cells(CMyTools::ToWstring(temp).c_str(), CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szMapName[ENUM_CLASS(m_eNextLevelID)]));
	if (E_FAIL == hr) {
		return E_FAIL;
	}

	if (FAILED(LoadMapInfoAsBianary())) {
		return E_FAIL;
	}

	m_strMessage = TEXT("로딩이 완료되었습니다..");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_Restart()
{
	m_strMessage = TEXT("텍스쳐를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("모델를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("셰이더를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("객체원형를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("정보를 불러오는 중입니다.");

	CInfoInstance::GetInstance()->Change_Level(m_eNextLevelID);

	m_strMessage = TEXT("로딩이 완료되었습니다..");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_FINAL()
{
	m_strMessage = TEXT("텍스쳐를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("모델를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("셰이더를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("객체원형를(을) 로딩 중 입니다.");

	m_strMessage = TEXT("정보를 불러오는 중입니다.");

	CInfoInstance::GetInstance()->Change_Level(m_eNextLevelID);

	_string temp = CInfoInstance::GetInstance()->m_szMapPath;
	temp.append(CInfoInstance::GetInstance()->m_szMapName[ENUM_CLASS(m_eNextLevelID)]);
	temp.append(".cel");
	HRESULT hr = {};
	hr = m_pGameInstance->Load_Cells(CMyTools::ToWstring(temp).c_str(), CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szMapName[ENUM_CLASS(m_eNextLevelID)]));
	if (E_FAIL == hr) {
		return E_FAIL;
	}

	if (FAILED(LoadMapInfoAsBianary())) {
		return E_FAIL;
	}

	m_strMessage = TEXT("로딩이 완료되었습니다..");

	m_isFinished = true;

	return S_OK;
}

HRESULT CLoader::Loading_For_Sounds()
{
	m_strMessage = TEXT("사운드를(을) 로딩 중 입니다.");
	const _tchar* pSoundFilePath = TEXT("../Bin/Resources/Sounds/");
	for (int iIndex = 0; iIndex < ENUM_CLASS(SOUND::SD_KIND::END); ++iIndex) {
		if (FAILED(m_pGameInstance->Load_Sound((SOUND::SD_KIND)iIndex, (_wstring(pSoundFilePath) + SOUND::SD_PATH::SD_KIND_STRING[iIndex]).c_str()))) {
			return E_FAIL;
		}
	}
	return S_OK;
}


HRESULT CLoader::LoadMapInfoAsBianary()
{
	{ // Chunk
		_string temp = CInfoInstance::GetInstance()->m_szMapPath;
		temp.append(CInfoInstance::GetInstance()->m_szMapName[ENUM_CLASS(m_eNextLevelID)]);
		temp.append(".bin");
		_wstring wstrPath = CMyTools::ToWstring(temp);
		HANDLE	hFile = CreateFile(wstrPath.c_str(),
			GENERIC_READ, NULL,
			NULL, OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL, NULL
		);

		if (hFile == INVALID_HANDLE_VALUE)
		{
			MessageBox(g_hWnd, wstrPath.c_str(), _T(" Load Fail"), MB_OK);
			return E_FAIL;
		}

		DWORD	dwByte(0);

		_uint iSize = {};
		if (!ReadFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr)) {
			return E_FAIL;
		}
		CChunk::CHUNK_DESC desc = {};
		desc.hFile = hFile;
		desc.dwByte = &dwByte;
		for (_uint i = 0; i < iSize; ++i) {
			CChunk* pChunk = { nullptr };
			if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CChunk>(g_iStaticLevel,
				ENUM_CLASS(m_eNextLevelID), LAYER_CHUNK, &desc, nullptr, (CGameObject**)&pChunk))) {
				return E_FAIL;
			}
			m_pChunks.push_back(pChunk);
		}
		CloseHandle(hFile);
	}
	{ // Cell
		CTerrain::TERRAIN_DESC DescTerrain = {};
		DescTerrain.pCells = m_pGameInstance->Find_Cells(CMyTools::ToWstring(CInfoInstance::GetInstance()->m_szMapName[ENUM_CLASS(m_eNextLevelID)]));
		if (FAILED(m_pGameInstance->Add_GameObject_ToLayer<CTerrain>(g_iStaticLevel, ENUM_CLASS(m_eNextLevelID), LAYER_CELL, &DescTerrain))) {
			return E_FAIL;
		}
	}
	{ // Marker
		_string temp = CInfoInstance::GetInstance()->m_szMapPath;
		temp.append(CInfoInstance::GetInstance()->m_szMapName[ENUM_CLASS(m_eNextLevelID)]);
		temp.append(".mar");
		_wstring wstrPath = CMyTools::ToWstring(temp);
		HANDLE	hFile = CreateFile(wstrPath.c_str(),
			GENERIC_READ, NULL,
			NULL, OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL, NULL
		);

		if (hFile == INVALID_HANDLE_VALUE)
		{
			MessageBox(g_hWnd, wstrPath.c_str(), _T(" Load Fail"), MB_OK);
			return E_FAIL;
		}

		DWORD	dwByte(0);

		_uint iSize = {};
		if (!ReadFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr)) {
			return E_FAIL;
		}
		m_pMarkers.resize(iSize);
		for (_uint i = 0; i < iSize; ++i)
		{
			m_pMarkers[i] = CMarker::Create();
			m_pMarkers[i]->LoadAsBinary(hFile, dwByte);
		}
		CloseHandle(hFile);
	}
	{ // TriggerBox

		_string temp = CInfoInstance::GetInstance()->m_szMapPath;
		temp.append(CInfoInstance::GetInstance()->m_szMapName[ENUM_CLASS(m_eNextLevelID)]);
		temp.append(".trg");
		_wstring wstrPath = CMyTools::ToWstring(temp);
		HANDLE	hFile = CreateFile(wstrPath.c_str(),
			GENERIC_READ, NULL,
			NULL, OPEN_EXISTING,
			FILE_ATTRIBUTE_NORMAL, NULL
		);

		if (hFile == INVALID_HANDLE_VALUE)
		{
			MessageBox(g_hWnd, wstrPath.c_str(), _T(" Load Fail"), MB_OK);
			return E_FAIL;
		}

		DWORD	dwByte(0);

		_uint iSize = {};
		if (!ReadFile(hFile, &iSize, sizeof(_uint), &dwByte, nullptr)) {
			return E_FAIL;
		}
		m_pTriggerBox.reserve(iSize);
		TRIGGERBOX_DESC Desc = {};
		CTriggerBox* pBox = { nullptr };
		for (_uint i = 0; i < iSize; ++i)
		{
			if (!ReadFile(hFile, &Desc, sizeof(TRIGGERBOX_DESC), &dwByte, nullptr)) {
				return E_FAIL;
			}
			m_pGameInstance->Add_GameObject_ToLayer<CTriggerBox>(g_iStaticLevel, ENUM_CLASS(m_eNextLevelID), LAYER_TRIGGER, &Desc, nullptr, (CGameObject**)(&pBox));
			m_pTriggerBox.push_back(pBox);
		}
		CloseHandle(hFile);
	}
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
