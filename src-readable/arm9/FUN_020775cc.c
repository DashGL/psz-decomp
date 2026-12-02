// FUN_020775cc - readable. matched: src/arm9/FUN_020775cc.c
/* Open a field chest with a random drop effect and sound, or spawn its item drop once closed. */
#include <psz_gameplay_v5.h>

void FieldChest_OpenOrSpawnDrop(FieldPropObj *chest)
{
    u64 rng_next;
    u32 fx_count = CHEST_DROP_FX_COUNT;
    VecFx32 chest_pos;

    if (FieldChest_CanOpen(chest)) {
        rng_next = g_FieldRngState[1] * g_FieldRngState[0] + g_FieldRngState[2];
        g_FieldRngState[0] = rng_next;
        if (fx_count)
            rng_next = (rng_next >> 32) * fx_count;
        chest_pos = chest->pos;
        chest->open_state = CHEST_OPEN_STATE;
        chest->open_substate = CHEST_OPEN_SUBSTATE;
        chest->drop_fx_id = g_ChestDropFxTable[GP5_AS_U32(rng_next >> 32)];
        chest->drop_pos = chest_pos;
        Sound_PlayFieldSe(chest->desc_slot->sfx_id);
    } else if (!chest->drop_spawned)
        chest->drop_spawned = FieldDrop_SpawnItem(g_FieldDropSpawner, 5, 1, chest->init_cfg->cfg_id);
}
