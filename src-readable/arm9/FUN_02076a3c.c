// FUN_02076a3c - readable. matched: src/arm9/FUN_02076a3c.c
/* Spawn a breakable container's shatter effect above pos, loading resource 46 for type-1 props or using kind 38. */
#include "psz_game_v8.h"

void G8Container_SpawnBreakFx(void *container_ptr, VecFx32 *pos)
{
    G8ContainerObj *container = G8_AS_CONTAINER_OBJ(container_ptr);
    G8FullEffectDesc fx_desc;
    VecFx32 spawn_pos;
    int ready = 0;
    int idx;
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
    if (container->meta->box_type == 1) {
        void *res_mgr = g_G8PropFxResourceMgr;
        if (res_mgr) {
            int res_key;
            u16 *res_entry;
            G8PropFxRes_BuildKey(&res_key, res_mgr, 46, 0);
            res_entry = G8PropFxRes_Lookup(res_mgr, &res_key);
            if (res_entry) {
                fx_desc.res_id_0 = res_entry[0];
                fx_desc.res_id_1 = res_entry[2];
                fx_desc.sub_ids[0] = res_entry[4];
                fx_desc.flags &= ~G8_FX_FLAG_ENABLE;
                fx_desc.rot_y = G8_AS_U16(G8Rand_NextMod(0));
                ready = 1;
            }
        }
    } else {
        fx_desc.effect_kind = 38;
        ready = 1;
    }
    spawn_pos = *pos;
    spawn_pos.y += FX32_HALF;
    fx_desc.pos = spawn_pos;
    if (ready)
        G8Effect_SpawnFromInitBuf(&fx_desc, 0, 0);
}
