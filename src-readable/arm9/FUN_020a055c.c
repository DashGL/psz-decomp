// FUN_020a055c - readable. matched: src/arm9/FUN_020a055c.c
/* Enable or clear a stage toggle object's active flag based on mode and target status. */
#include <psz_hud_sys.h>

#ifdef __cplusplus
extern "C" {
#endif

void StageToggleObj_SetMode(StageToggleObj *toggle_obj, int mode)
{
    switch (mode) {
    case 0: {
        StageToggleTarget *target = toggle_obj->target;
        if (target) {
            int ready = Hud_BoolEnum(target->status_flags & STAGE_TOGGLE_STATE_BIT);
            if (ready)
                toggle_obj->state_flags |= STAGE_TOGGLE_STATE_BIT;
        }
        break;
    }
    case 1:
        toggle_obj->state_flags &= ~STAGE_TOGGLE_STATE_BIT;
        break;
    }
}

#ifdef __cplusplus
}
#endif
