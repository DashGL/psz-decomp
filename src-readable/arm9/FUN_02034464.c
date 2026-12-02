// FUN_02034464 - readable. matched: src/arm9/FUN_02034464.c
/* Update the active stage light controller stored in the global lighting state. */
#include <psz_stage_v2.h>

void StageLight_UpdateGlobal(void)
{
    void *light_ctrl = g_StageLightGlobal.active_ctrl;
    if (light_ctrl)
        StageLight_UpdateCtrl(light_ctrl);
}
