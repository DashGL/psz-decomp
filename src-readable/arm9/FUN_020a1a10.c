// FUN_020a1a10 - readable. matched: src/arm9/FUN_020a1a10.c
/* Evaluate a stage portal condition for mode 0 (active/global), 1 (state bit), or 2 (trigger). */
#include <psz_hud_sys.h>

int StagePortalObj_CheckCondition(StagePortalObj *portal, int mode)
{
    switch (mode) {
    case 0:
        if (portal->active_flag)
            return 1;
        if (StagePortal_IsGlobalReady())
            return 1;
        break;
    case 1:
        if (portal->state_bits & STAGE_TOGGLE_STATE_BIT)
            return 1;
        break;
    case 2:
        if (StageChildTrigger_IsActive(&portal->trigger))
            return 1;
        break;
    }
    return 0;
}
