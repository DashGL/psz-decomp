// FUN_02081900 - readable. matched: src/arm9/FUN_02081900.c
/* Populate a full effect spawn descriptor by kind (0, 1, or default), override Y height and uniform scale, and spawn it. */
#include "psz_game_v8.h"

void StageObj_SpawnScaledEffect(G8StagePosOwner *owner, int kind, fx32 height, fx32 uniform_scale)
{
    G8FullEffectDesc fx_desc;
    VecFx32 spawn_pos;
    VecFx32 scale_vec;
    fx_desc.res_id_0 = G8_FX_ID_NONE;
    fx_desc.res_id_1 = G8_FX_ID_NONE;
    {
        int idx;
        for (idx = 0; idx < 5; idx++)
            fx_desc.sub_ids[idx] = G8_FX_ID_NONE;
    }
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
    fx_desc.flags |= G8_FX_FLAG_ENABLE;
    fx_desc.field_44 = -1;
    fx_desc.field_48 = -1;
    fx_desc.field_4c = -1;
    fx_desc.field_50 = 0;
    fx_desc.effect_kind = G8_FX_DEFAULT_KIND;
    fx_desc.owner_id = -1;
    fx_desc.field_5c = 0;
    fx_desc.field_60 = 0;
    if (kind == 0)
        fx_desc.effect_kind = 0x26;
    else if (kind == 1)
        fx_desc.effect_kind = 0x94;
    else {
        fx_desc.effect_kind = 0x24;
        fx_desc.field_44 = 1;
        fx_desc.field_48 = 0x10;
        fx_desc.field_4c = -1;
    }
    spawn_pos = owner->pos;
    spawn_pos.y = height;
    fx_desc.pos = spawn_pos;
    scale_vec.x = uniform_scale;
    scale_vec.y = uniform_scale;
    scale_vec.z = uniform_scale;
    fx_desc.scale = scale_vec;
    G8Effect_SpawnFromInitBuf(&fx_desc, 0, 0);
}
