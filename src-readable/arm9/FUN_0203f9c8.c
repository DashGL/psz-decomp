// FUN_0203f9c8 - readable. matched: src/arm9/FUN_0203f9c8.c
/* Drive async enemy/%s.narc loads via g_EnemyNames[69] and poll the Slot-1 stage overlay. */
#include <psz_enemy.h>

#define kEnemyPathFmt    DAT_020f8b30
#define kEnemyDirPrefix  DAT_020f8b3c
#define kEnemyNarcExt    DAT_020f8b44
#define g_EnemyNames     DAT_020f9e6c
extern const char DAT_020f8b30[];
extern const char DAT_020f8b3c[];
extern const char DAT_020f8b44[];
extern const char *DAT_020f9e6c[];

void EnemyResourceCache_Poll(EnemyResourceCache *cache)
{
    char path[64];
    int i;
    int current = cache->loading_slot;
    EnemyResourceSlot *slot;
    NARCArchive *narc;

    if (current < 0) {
        for (i = 0; i < ENEMY_CACHE_SLOT_COUNT; i++) {
            int enemy_id = cache->pending_ids[i];
            if (enemy_id != -1) {
                slot = &cache->slots[i];
                crt_snprintf(path, sizeof(path), kEnemyPathFmt, kEnemyDirPrefix, g_EnemyNames[enemy_id], kEnemyNarcExt);
                narc = psz_new(sizeof(NARCArchive));
                if (narc)
                    narc = NARC_Ctor(narc, slot->mount_name, cache->heap);
                slot->narc = narc;
                NARC_LoadAsync(narc, path, 0);
                slot->active = 1;
                cache->loading_slot = i;
                break;
            }
        }
    } else {
        slot = &cache->slots[current];
        narc = slot->narc;
        if (!narc) {
            EnemyResourceSlot_Reset(slot);
            cache->loading_slot = -1;
        } else if (narc->state == NARC_STATE_MOUNTED) {
            slot->enemy_id = cache->pending_ids[current];
            EnemyResourceSlot_MountAssets(cache, slot);
            cache->pending_ids[cache->loading_slot] = -1;
            cache->loading_slot = -1;
        }
    }
    if (cache->stage_overlay)
        OverlaySlot_Poll(cache->stage_overlay);
}
