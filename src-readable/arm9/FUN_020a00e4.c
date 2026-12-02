// FUN_020a00e4 - readable. matched: src/arm9/FUN_020a00e4.c
/* Check whether a stage area object's primary area flag bit is active for query mode 0. */
#include <psz_hud_sys.h>

#ifdef __cplusplus
extern "C" {
#endif

int StageAreaObj_IsTriggered(StageAreaObj *area_obj, int query_mode)
{
    if (query_mode == 0) {
        int active = Hud_BoolEnum(*area_obj->area_flags & STAGE_AREA_FLAG_ACTIVE);
        if (active)
            return 1;
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
