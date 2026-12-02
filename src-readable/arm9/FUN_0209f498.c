// FUN_0209f498 - readable. matched: src/arm9/FUN_0209f498.c
/* Construct a floating stage icon object, lifting its base Y coordinate and hashing the stage world clock seed. */
#include <psz_ui_v5.h>

StageFloatIconObj *StageFloatIconObj_Ctor(StageFloatIconObj *icon, void *spawn_desc)
{
    StageObj_Ctor(icon, spawn_desc, STAGE_FLOAT_ICON_TYPE_ID);
    icon->vtable = g_StageFloatIconVtable;
    icon->icon_desc = *icon->desc_holder;
    icon->bob_phase = 0;
    icon->base_pos = icon->spawn_pos;
    icon->seed_val = 0;
    icon->seed_val = g_StageWorldClock->stage_seed;
    icon->seed_val = StageSeed_NextHash(icon->seed_val);
    icon->base_pos.y += STAGE_FLOAT_ICON_Y_LIFT;
    return icon;
}
