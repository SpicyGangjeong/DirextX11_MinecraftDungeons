#include "pch.h"
#include "Engine_Define.h"
#include "SoundSrc.h"


using namespace Engine::SOUND;

const _tchar* const SD_PATH::SD_KIND_STRING[SD_KIND_COUNT] = {
#pragma region BOW
	TEXT("Bow/Sfx_bowHit-001_soundWave.ogg"),
	TEXT("Bow/Sfx_bowHit-002_soundWave.ogg"),
	TEXT("Bow/Sfx_item_bowHitLovika-001_soundWave.ogg"),
	TEXT("Bow/Sfx_item_bowHitLovika-002_soundWave.ogg"),
	TEXT("Bow/Sfx_item_bowHitLovika-003_soundWave.ogg"),
	TEXT("Bow/Sfx_item_bowHitLovika-004_soundWave.ogg"),
	TEXT("Bow/Sfx_item_bowLoad-001_soundWave.ogg"),
	TEXT("Bow/Sfx_item_bowLoad-002_soundWave.ogg"),
	TEXT("Bow/Sfx_item_bowLoad-003_soundWave.ogg"),
	TEXT("Bow/Sfx_item_bowLoad-004_soundWave.ogg"),
	TEXT("Bow/Sfx_item_bowPlace-001_soundWave.ogg"),
	TEXT("Bow/Sfx_item_bowShoot-001_soundWave.ogg"),
	TEXT("Bow/Sfx_item_bowShoot-002_soundWave.ogg"),
	TEXT("Bow/Sfx_item_bowShoot-003_soundWave.ogg"),
#pragma endregion Bow
#pragma region DAGGER
	TEXT("Dagger/P3_sfx_item_daggersUnique3Swing-001.ogg"),
	TEXT("Dagger/P3_sfx_item_daggersUnique3Swing-002.ogg"),
	TEXT("Dagger/P3_sfx_item_daggersUnique3Swing-003.ogg"),
	TEXT("Dagger/Sfx_misc_swordHit-001_soundWave.ogg"),
	TEXT("Dagger/Sfx_misc_swordHit-002_soundWave.ogg"),
	TEXT("Dagger/Sfx_misc_swordHit-003_soundWave.ogg"),
	TEXT("Dagger/Sfx_misc_swordHit-004_soundWave.ogg"),
#pragma endregion Dagger
#pragma region EMERALD
	TEXT("Emerald/Sfx_item_emeraldBurstOutPing-001_soundWave.ogg"),
	TEXT("Emerald/Sfx_item_emeraldBurstOutPing-002_soundWave.ogg"),
	TEXT("Emerald/Sfx_item_emeraldBurstOutPing-003_soundWave.ogg"),
	TEXT("Emerald/Sfx_item_emeraldCollect-001_soundWave.ogg"),
	TEXT("Emerald/Sfx_item_emeraldCollect-002_soundWave.ogg"),
	TEXT("Emerald/Sfx_item_emeraldCollectAlt-001_soundWave.ogg"),
	TEXT("Emerald/Sfx_item_emeraldCollectAlt-002_soundWave.ogg"),
	TEXT("Emerald/Sfx_item_emeraldDropAlt-001_soundWave.ogg"),
	TEXT("Emerald/Sfx_item_emeraldDropAlt-002_soundWave.ogg"),
	TEXT("Emerald/Sfx_item_emeraldDropAlt-003_soundWave.ogg"),
	TEXT("Emerald/Sfx_item_emeraldDropAlt-004_soundWave.ogg"),
#pragma endregion Emerald
#pragma region EXPLODE
	TEXT("Explode/Sfx_multi_explode-001_soundWave.ogg"),
	TEXT("Explode/Sfx_multi_explode-002_soundWave.ogg"),
	TEXT("Explode/Sfx_multi_explode-003_soundWave.ogg"),
	TEXT("Explode/Sfx_multi_explode-004_soundWave.ogg"),
#pragma endregion Explode
#pragma region MOBSPAWNER
	TEXT("MobSpawner/Sfx_mob_mobspawnaCageLoop-001.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobspawnaCageScatterer-001.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobspawnaCageScatterer-002.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobspawnaCageScatterer-003.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobspawnaDeath-001.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobspawnaHit-001.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobspawnaHit-002.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobspawnaHit-003.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobspawnaIdle-001.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobspawnaIdle-002.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobspawnaIdle-003.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobspawnaIdle-004.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobspawnaIdle-005.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobspawnaIdleUp-001.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobspawnaIdleUp-002.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobspawnaIdleUp-003.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobspawnaIdleUp-004.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobspawnaIdleUp-005.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobSpawnerDeath-001_soundWave.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobSpawnerHurt-001_soundWave.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobSpawnerHurt-002_soundWave.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobSpawnerHurt-003_soundWave.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobSpawnerIdle-001_soundWave.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobSpawnerIdle-002_soundWave.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobSpawnerIdle-003_soundWave.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobSpawnerIdle-004_soundWave.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobSpawnerIdle-005_soundWave.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobSpawnerIdle-006_soundWave.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobSpawnerSpawn-001_soundWave.ogg"),
	TEXT("MobSpawner/Sfx_mob_mobSpawnerSpawn-002_soundWave.ogg"),
#pragma endregion Mobspawner
#pragma region PLAYER
	TEXT("Player/S1_sfx_flair_HealingRay.ogg"),
	TEXT("Player/Sfx_multi_playerRespawn-001_soundWave.ogg"),
	TEXT("Player/Sfx_multi_playerRespawn-002_soundWave.ogg"),
	TEXT("Player/Sfx_multi_playerRespawnBass-001_soundWave.ogg"),
	TEXT("Player/Sfx_playerDead-001_soundWave.ogg"),
	TEXT("Player/Sfx_player_heartbeat-001_soundWave.ogg"),
	TEXT("Player/Sfx_player_stepGrass-001_soundWave.ogg"),
	TEXT("Player/Sfx_player_stepGrass-002_soundWave.ogg"),
	TEXT("Player/Sfx_player_stepGrass-003_soundWave.ogg"),
	TEXT("Player/Sfx_player_stepGrass-004_soundWave.ogg"),
	TEXT("Player/Sfx_player_stepGrass-005_soundWave.ogg"),
	TEXT("Player/Sfx_player_stepGrass-006_soundWave.ogg"),
	TEXT("Player/Sfx_player_stepGravel-001_soundWave.ogg"),
	TEXT("Player/Sfx_player_stepGravel-002_soundWave.ogg"),
	TEXT("Player/Sfx_player_stepGravel-003_soundWave.ogg"),
	TEXT("Player/Sfx_player_stepGravel-004_soundWave.ogg"),
	TEXT("Player/Sfx_player_stepStone-001_soundWave.ogg"),
	TEXT("Player/Sfx_player_stepStone-002_soundWave.ogg"),
	TEXT("Player/Sfx_player_stepStone-003_soundWave.ogg"),
	TEXT("Player/Sfx_player_stepStone-004_soundWave.ogg"),
	TEXT("Player/Sfx_player_stepStone-005_soundWave.ogg"),
	TEXT("Player/Sfx_player_stepStone-006_soundWave.ogg"),
#pragma endregion Player
#pragma region PORTAL
	TEXT("Portal/D6_sfx_endPortalActivate.ogg"),
	TEXT("Portal/D6_sfx_endPortalActiveIdle.ogg"),
	TEXT("Portal/D6_sfx_endPortalDenied-001.ogg"),
	TEXT("Portal/D6_sfx_endPortalDenied-002.ogg"),
	TEXT("Portal/D6_sfx_endPortalDenied-003.ogg"),
#pragma endregion Portal
#pragma region SKELETON
	TEXT("Skeleton/Sfx_mob_skeletonDeath-001_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonDeath-002_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonDeath-003_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonDeath-004_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonDeath-005_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonDeath-006_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonDeath-007_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonHurt-001_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonHurt-002_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonHurt-003_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonHurt-004_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonIdle-001_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonIdle-002_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonIdle-003_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonNoveltySpin-001_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonStep-001_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonStep-002_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonStep-003_soundWave.ogg"),
	TEXT("Skeleton/Sfx_mob_skeletonStep-004_soundWave.ogg"),
#pragma endregion Skeleton
#pragma region UI
	TEXT("UI/Sfx_ui_MinecraftLevelUp.ogg"),
	TEXT("UI/Sfx_ui_startGame.ogg"),
	TEXT("UI/Sfx_ui_startGameAlt.ogg"),
#pragma endregion ui
#pragma region ZOMBIE
	TEXT("Zombie/Sfx_mob_huskNovelty-001_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieAttack-001_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieAttack-002_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieAttack-003_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieAttack-004_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieDeath-001_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieDeath-002_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieDeath-003_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieHurt-001_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieHurt-002_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieIdle-001_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieIdle-002_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieIdle-003_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombiePre-001_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombiePre-002_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombiePre-003_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombiePreAttack-001_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombiePreAttack-002_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombiePreAttack-003_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombiePreAttack-004_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombiePreAttack-005_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombiePreAttack-006_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombiePreAttack-007_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombiePreAttack-008_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombiePreAttack-009_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieStepGeneric-001_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieStepGeneric-002_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieStepGeneric-003_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieStepGeneric-004_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieStepGeneric-005_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieWhoosh-001_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieWhoosh-002_soundWave.ogg"),
	TEXT("Zombie/Sfx_mob_zombieWhoosh-003_soundWave.ogg"),
#pragma endregion Zombie
#pragma region CADENZA
	TEXT("Cadenza/SK_cadenza00.wav"),
	TEXT("Cadenza/SK_cadenza01.wav"),
#pragma endregion Cadenza
#pragma region DANCEOFFURY
	TEXT("Danceoffury/SK_danceoffury00.wav"),
	TEXT("Danceoffury/SK_danceoffury01.wav"),
	TEXT("Danceoffury/SK_danceoffury02.wav"),
	TEXT("Danceoffury/SK_danceoffury03.wav"),
#pragma endregion DanceOfFury
#pragma region DISTORTION
	TEXT("Distortion/SK_distortion00.wav"),
	TEXT("Distortion/SK_distortion01.wav"),
	TEXT("Distortion/SK_distortion02.wav"),
	TEXT("Distortion/SK_distortion03.wav"),
#pragma endregion Distortion
#pragma region GLOWINGBRAND
	TEXT("Glowingbrand/SK_glowingbrand00.wav"),
	TEXT("Glowingbrand/SK_glowingbrand01.wav"),
	TEXT("Glowingbrand/SK_glowingbrand02.wav"),
	TEXT("Glowingbrand/SK_glowingbrand03.wav"),
#pragma endregion Glowingbrand
#pragma region NIGHTMARE
	TEXT("Nightmare/SK_nightmare00.wav"),
	TEXT("Nightmare/SK_nightmare01.wav"),
	TEXT("Nightmare/SK_nightmare02.wav"),
	TEXT("Nightmare/SK_nightmare10.wav"),
	TEXT("Nightmare/SK_nightmare11.wav"),
	TEXT("Nightmare/SK_nightmare12.wav"),
#pragma endregion Nightmare
#pragma region RAGESPEAR
	TEXT("RageSpear/SK_ragespear00.wav"),
	TEXT("RageSpear/SK_ragespear01.wav"),
	TEXT("RageSpear/SK_ragespear02.wav"),
	TEXT("RageSpear/SK_ragespear03.wav"),
#pragma endregion RageSpear
#pragma region SHADOWDOT
	TEXT("Shadowdot/SK_shadowdot00.wav"),
	TEXT("Shadowdot/SK_shadowdot01.wav"),
	TEXT("Shadowdot/SK_shadowdot02.wav"),
#pragma endregion ShadowDot
#pragma region SHADOWTRAP
	TEXT("Shadowtrap/SK_shadowtrap00.wav"),
	TEXT("Shadowtrap/SK_shadowtrap01.wav"),
#pragma endregion ShadowTrap
#pragma region SILENTSMASHER
	TEXT("SilentSmasher/SK_silentsmasher00.wav"),
	TEXT("SilentSmasher/SK_silentsmasher01.wav"),
	TEXT("SilentSmasher/SK_silentsmasher02.wav"),
	TEXT("SilentSmasher/SK_silentsmasher03.wav"),
#pragma endregion SilentSmasher
#pragma region MELEE
	TEXT("Melee/melee00.wav"),
	TEXT("Melee/melee01.wav"),
	TEXT("Melee/melee02.wav"),
	TEXT("Melee/melee10.wav"),
	TEXT("Melee/melee11.wav"),
	TEXT("Melee/melee12.wav"),
	TEXT("Melee/melee20.wav"),
	TEXT("Melee/melee21.wav"),
	TEXT("Melee/melee22.wav"),
#pragma endregion Melee
#pragma region DASH
	TEXT("Dash/SK_Dash00.wav"),
	TEXT("Dash/SK_Dash01.wav"),
	TEXT("Dash/SK_Dash10.wav"),
	TEXT("Dash/SK_Dash11.wav"),
	TEXT("Dash/SK_Dash12.wav"),
	TEXT("Dash/SK_Dash13.wav"),
#pragma endregion Dash
#pragma region ENV
	TEXT("ENV/Burn.wav"),
#pragma endregion ENV
#pragma region BGM
	TEXT("BGM/Valtan_Intro.wav"),
	TEXT("BGM/Valtan_BGM.wav"),
	TEXT("BGM/Forge.mp3"),
	TEXT("BGM/Arena0.mp3"),
	TEXT("BGM/Arena1.mp3"),
#pragma endregion bgm
#pragma region VALTAN
	TEXT("Valtan/HammerFall0.wav"),
	TEXT("Valtan/Spin0.wav"),
	TEXT("Valtan/Spin1.wav"),
	TEXT("Valtan/Spin2.wav"),
	TEXT("Valtan/Strike0.wav"),
	TEXT("Valtan/Strike1.wav"),
	TEXT("Valtan/Strike2.wav"),
	TEXT("Valtan/Dash0.wav"),
	TEXT("Valtan/Dash1.wav"),
	TEXT("Valtan/Dash2.wav"),
	TEXT("Valtan/Dash3.wav"),
	TEXT("Valtan/Dash4.wav"),
	TEXT("Valtan/Dash5.wav"),
	TEXT("Valtan/Final0.wav"),
	TEXT("Valtan/Final1.wav"),
#pragma endregion Valtan

};


// 배열 크기와 enum 끝값(END)이 반드시 일치해야 함
static_assert(SD_KIND_COUNT == _countof(SD_PATH::SD_KIND_STRING),
	"SD_KIND num SD_PATH::SD_KIND_STRING array num not match "
	"match same num");
