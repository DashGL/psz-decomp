// FUN_02074e9c - readable. matched: src/arm9/FUN_02074e9c.c
/* Allocate a stage effect slot, populate its descriptor from the area effect table, spawn it, and bind it to the slot. */
#include "psz_game_v8.h"

int StageFx_SpawnByResource(void *owner_ptr, int res_idx, int enabled, int extra)
{
    G8StageFxOwner *owner = G8_AS_STAGE_FX_OWNER(owner_ptr);
    int slot_idx = G8StageFx_FindFreeSlot(owner);
    if (slot_idx == -1)
        return -1;
    {
        u16 *res_ids = G8StageOverlay_GetFxTable(g_G8StageOverlayCtx, **owner->area_id_ptr, res_idx);
        G8FullEffectDesc fx_desc;
        int idx;
        G8SpawnedFxByte *spawned;
        fx_desc.res_id_0 = G8_FX_ID_NONE;
        fx_desc.res_id_1 = G8_FX_ID_NONE;
        for (idx = 0; idx < 5; idx++)
            fx_desc.sub_ids[idx] = G8_FX_ID_NONE;
        fx_desc.param_10 = -1;
        fx_desc.param_14 = -1;
        fx_desc.play_rate = FX32_ONE;
        fx_desc.flags = 0;
        vec3_set(&fx_desc.pos, 0, 0, 0);
        vec3_set(&fx_desc.scale, FX32_ONE, FX32_ONE, FX32_ONE);
        fx_desc.rot_x = 0;
        fx_desc.rot_y = 0;
        fx_desc.rot_z = 0;
        fx_desc.rot_w = 0;
        fx_desc.field_40 = -1;
        fx_desc.field_44 = -1;
        fx_desc.field_48 = -1;
        fx_desc.field_4c = -1;
        fx_desc.field_50 = 0;
        fx_desc.flags |= G8_FX_FLAG_ENABLE;
        fx_desc.effect_kind = G8_FX_DEFAULT_KIND;
        fx_desc.owner_id = -1;
        fx_desc.field_5c = 0;
        fx_desc.field_60 = 0;
        fx_desc.res_id_0 = res_ids[0];
        fx_desc.res_id_1 = res_ids[1];
        for (idx = 0; idx < 5; idx++)
            fx_desc.sub_ids[idx] = res_ids[idx + 2];
        if (enabled)
            fx_desc.flags |= G8_FX_FLAG_ENABLE;
        else
            fx_desc.flags &= ~G8_FX_FLAG_ENABLE;
        spawned = G8_AS_FX_BYTE(G8Effect_SpawnFromInitBuf(&fx_desc, 0, 0));
        if (spawned)
            spawned->fx_layer = 7;
        return G8StageFx_BindSlot(owner, spawned, slot_idx, extra);
    }
}
