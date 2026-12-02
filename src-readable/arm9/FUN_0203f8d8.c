// FUN_0203f8d8 - readable. matched: src/arm9/FUN_0203f8d8.c
/* Construct EnemyResourceCache: allocate 3 EnemyResourceSlots ("e0".."e2"),
 * initialize pending queue, and register the enemy sound bank. */
#include <psz_enemy.h>

#define kSlotMountFmt   DAT_020f8b10
#define kSoundPathFmt   DAT_020f8b18
#define kEnemySoundName DAT_020f8b28
extern const char DAT_020f8b10[];
extern const char DAT_020f8b18[];
extern const char DAT_020f8b28[];
extern void *FUN_0208f068(void);
extern u32 FUN_0208ef48(void *, const char *, int);

EnemyResourceCache *EnemyResourceCache_Ctor(EnemyResourceCache *cache)
{
    int i;
    void *snd_mgr;
    char path[64];

    cache->stage_overlay = 0;
    cache->slots = 0;
    cache->slot_count = 0;
    cache->pending_ids = 0;
    cache->loading_slot = -1;
    cache->heap = 0;
    cache->_pad18[0] = 0;
    cache->_pad18[1] = 0;
    cache->_pad18[2] = 0;
    cache->sound_bank_id = ~0u;
    cache->slots = psz_new_array(ENEMY_CACHE_SLOT_COUNT * sizeof(*cache->slots));
    cache->pending_ids = psz_new_array(ENEMY_CACHE_SLOT_COUNT * sizeof(*cache->pending_ids));
    cache->slot_count = ENEMY_CACHE_SLOT_COUNT;
    for (i = 0; i < cache->slot_count; i++) {
        EnemyResourceSlot *slot = &cache->slots[i];
        EnemyResourceSlot_Reset(slot);
        crt_snprintf(slot->mount_name, sizeof(slot->mount_name), kSlotMountFmt, i);
        cache->pending_ids[i] = -1;
    }
    snd_mgr = FUN_0208f068();
    if (snd_mgr) {
        crt_snprintf(path, sizeof(path), kSoundPathFmt, kEnemySoundName);
        cache->sound_bank_id = FUN_0208ef48(snd_mgr, path, 14);
    }
    return cache;
}
