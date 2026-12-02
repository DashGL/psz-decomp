// FUN_0209a4f4 - readable. matched: src/arm9/FUN_0209a4f4.c
/* Validate and return a stage hit proxy mode index in 0..5, or -1 for unsupported modes. */
#include <psz_ui_v5.h>

s32 StageHitProxy_MapModeIndex(void *proxy, s32 hit_mode)
{
    if (hit_mode == 0)
        return 0;
    if (hit_mode == 1)
        return 1;
    if (hit_mode == 2)
        return 2;
    if (hit_mode == 3)
        return 3;
    if (hit_mode == 4)
        return 4;
    if (hit_mode == STAGE_HIT_PROXY_MODE_MAX)
        return STAGE_HIT_PROXY_MODE_MAX;
    return STAGE_HIT_PROXY_NONE;
}
