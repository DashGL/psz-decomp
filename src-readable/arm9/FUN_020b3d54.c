// FUN_020b3d54 - readable. matched: src/arm9/FUN_020b3d54.c
/* Respawn all unspawned field drop entries belonging to the active room and initialize the pool's idle FX. */
#include <psz_ui_v7.h>

void DropPool_RespawnRoomItems(DropPoolOwner *owner)
{
    StageFxSpawnDesc fx_desc;
    s32 cur_room_key;
    BagItemKey4 item_key_copy;

    RoomKey_BuildCurrent(&cur_room_key, UIV7_AS_PTR(RoomStateCtx, g_StageGimmickRoomCtx)->room_key);
    for (s32 idx = 0; idx < DROP_POOL_CAPACITY; idx++) {
        item_key_copy = g_DropPoolEntries[idx].item_key;
        {
            s32 is_empty = UIV7_KEY4_IS_EMPTY(item_key_copy);
            s32 should_spawn = 0;
            if (!is_empty && !g_DropPoolEntries[idx].actor_ptr && RoomKey_Matches(g_DropPoolEntries[idx].room_key, &cur_room_key))
                should_spawn = 1;
            if (should_spawn)
                g_DropPoolEntries[idx].actor_ptr = DropActor_Spawn(&g_DropPoolEntries[idx].item_key, &g_DropPoolEntries[idx].position, g_DropPoolEntries[idx].drop_id);
        }
    }
    SpawnFxDesc_Init(UIV7_AS_PTR(NpcSpawnEffectDesc, &fx_desc));
    fx_desc.fx_kind = DROP_POOL_IDLE_FX_KIND;
    {
        void *fx_ptr = DropIdleFx_Create(&fx_desc, 5, 0);
        owner->idle_fx_obj = fx_ptr;
        if (fx_ptr)
            DropIdleFx_SetActive(fx_ptr, 0);
    }
}
