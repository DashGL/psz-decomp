// FUN_020a1908 - readable. matched: src/arm9/FUN_020a1908.c
/* Allocate and construct a stage portal switch object from its spawn descriptor. */
#include <psz_ui_v2.h>

void *StagePortalSwitch_Create(void *spawn_desc)
{
    void *portal_sw = psz_new(STAGE_PORTAL_SWITCH_BYTES);

    if (portal_sw)
        portal_sw = StagePortalSwitch_Ctor(portal_sw, spawn_desc);
    return portal_sw;
}
