// FUN_0203fb00 - readable. matched: src/arm9/FUN_0203fb00.c
/* Synchronously load and mount "enemy/<name>.narc" for enemy_id if not already cached. */
#include <psz_enemy.h>

#define kEnemyPathFmt    DAT_020f8b4c
#define kEnemyDirPrefix  DAT_020f8b58
#define kEnemyNarcExt    DAT_020f8b60
#define g_EnemyNames     DAT_020f9e6c
extern const char DAT_020f8b4c[];
extern const char DAT_020f8b58[];
extern const char DAT_020f8b60[];
extern const char *DAT_020f9e6c[];

void EnemyResourceCache_LoadSync(EnemyResourceCache *cache, int enemy_id)
{
    char path[64];
    EnemyResourceSlot *slot;
    NARCArchive *narc;

    if (EnemyResourceCache_IsLoadedOrQueued(cache, enemy_id))
        return;
    slot = EnemyResourceCache_FindFreeSlot(cache);
    crt_snprintf(path, sizeof(path), kEnemyPathFmt, kEnemyDirPrefix, g_EnemyNames[enemy_id], kEnemyNarcExt);
    narc = psz_new(sizeof(NARCArchive));
    if (narc)
        narc = NARC_Ctor(narc, slot->mount_name, cache->heap);
    slot->narc = narc;
    NARC_LoadSync(narc, path, 0);
    slot->enemy_id = enemy_id;
    slot->active = 1;
    EnemyResourceSlot_MountAssets(cache, slot);
}
