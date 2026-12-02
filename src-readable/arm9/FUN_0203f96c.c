// FUN_0203f96c - readable. matched: src/arm9/FUN_0203f96c.c
/* Destroy EnemyResourceCache: unload enemy SE bank, release all slots and
 * queues, tear down stage overlay/aux subsystems, and delete the enemy heap. */
#include <psz_enemy.h>

#ifdef __cplusplus
struct EnemyHeapObj {
    virtual ~EnemyHeapObj();
    u8 data[28];
};
#endif

extern "C" {
extern void *FUN_0208f068(void);
extern void FUN_0208efd4(void *, u32);
extern void FUN_02074d9c(EnemyResourceCache *);
extern void FUN_0204030c(EnemyResourceCache *);
extern void FUN_02040198(EnemyResourceCache *);
}

extern "C" EnemyResourceCache *EnemyResourceCache_Dtor(EnemyResourceCache *cache)
{
    void *snd_mgr = FUN_0208f068();

    if (snd_mgr)
        FUN_0208efd4(snd_mgr, cache->sound_bank_id);
    EnemyResourceCache_UnloadAll(cache);
    if (cache->slots) {
        psz_delete_buf(cache->slots);
        cache->slots = 0;
    }
    if (cache->pending_ids) {
        psz_delete_buf(cache->pending_ids);
        cache->pending_ids = 0;
    }
    FUN_02074d9c(cache);
    FUN_0204030c(cache);
    FUN_02040198(cache);
    if (cache->heap) {
        delete (EnemyHeapObj *)cache->heap;
        cache->heap = 0;
    }
    return cache;
}
