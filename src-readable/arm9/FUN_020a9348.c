// FUN_020a9348 - readable. matched: src/arm9/FUN_020a9348.c
/* Return 1 if the current area key is specially open and area flag bit 5 is clear. */
#include <psz_hud_sys.h>

#ifdef __cplusplus
extern "C" {
#endif

int PlayerCond_CheckAreaOpen(void *cond_ctx)
{
    AreaKeyDesc area_key;
    int area_open = 0;

    AreaMgr_GetAreaKey(&area_key, g_AreaMgr);
    if (AreaKey_IsSpecialOpen(&area_key)) {
        int locked = Hud_BoolEnum(g_AreaMgr->area_flags & 32);
        if (!locked)
            area_open = 1;
    }
    return area_open;
}

#ifdef __cplusplus
}
#endif
