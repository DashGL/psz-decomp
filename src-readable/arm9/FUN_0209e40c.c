// FUN_0209e40c - readable. matched: src/arm9/FUN_0209e40c.c
/* Allocate and construct a stage switch object from its spawn descriptor. */
#include <psz_ui_v5.h>

StageSwitchObj *StageSwitchObj_Create(void *spawn_desc)
{
    StageSwitchObj *sw = psz_new(STAGE_SWITCH_ALLOC_BYTES);

    if (sw)
        sw = StageSwitchObj_Ctor(sw, spawn_desc);
    return sw;
}
