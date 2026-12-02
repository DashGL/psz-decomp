// FUN_020b4580 - readable. matched: src/arm9/FUN_020b4580.c
/* Spawn a beacon tech effect half a fixed-point unit above a drop-item effect's current position. */
#include <psz_ui_v3.h>

void *DropItemFx_SpawnBeacon(DropItemFxObj *fx)
{
    VecFx32 base_pos = fx->effect->position;
    VecFx32 raised_pos;
    TechEffectRequest req;

    TechRequest_Reset(&req);
    vec3_set(&raised_pos, base_pos.x, base_pos.y + DROP_ITEM_BEACON_HEIGHT_BIAS, base_pos.z);
    req.position = raised_pos;
    req.param_a = DROP_ITEM_BEACON_MODE;
    req.param_b = DROP_ITEM_BEACON_TYPE;
    req.param_c = DROP_ITEM_BEACON_PARAM;
    req.effect_id = DROP_ITEM_BEACON_FX_ID;
    return TechEffect_Dispatch(&req, 0, 0);
}
