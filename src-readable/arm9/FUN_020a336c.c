// FUN_020a336c - readable. matched: src/arm9/FUN_020a336c.c
/* Allocate and construct a multi-slot stage switch object from its spawn descriptor. */
#include <psz_ui_v2.h>

void *StageMultiSwitch_Create(void *spawn_desc)
{
    void *multi_sw = psz_new(STAGE_MULTI_SWITCH_BYTES);

    if (multi_sw)
        multi_sw = StageMultiSwitch_Ctor(multi_sw, spawn_desc);
    return multi_sw;
}
