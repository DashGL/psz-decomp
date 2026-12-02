// FUN_02081080 - readable. matched: src/arm9/FUN_02081080.c
/* Evaluate one of five portal condition modes against portal flags, sub-state, and world event. */
#include <psz_gameplay_v2.h>

int StagePortal_CheckCondition(StagePortalObj *portal, s32 check_mode)
{
    if (check_mode == STAGE_PORTAL_MODE_A) {
        if (portal->portal_flags & STAGE_PORTAL_FLAG_A)
            return 1;
    } else if (check_mode == STAGE_PORTAL_MODE_B) {
        if (portal->portal_flags & STAGE_PORTAL_FLAG_B)
            return 1;
    } else if (check_mode == STAGE_PORTAL_MODE_C) {
        if (GP2_ENUM_BOOL(portal->sub->flags & STAGE_PORTAL_SUB_FLAG_C))
            return 1;
    } else if (check_mode == STAGE_PORTAL_MODE_D) {
        Gp2BoolEnum event_active;
        if (GP2_ENUM_BOOL(portal->sub->flags & STAGE_PORTAL_SUB_FLAG_DE))
            return 1;
        event_active = GP2_ENUM_FALSE;
        if (g_WorldEventStatePtr && *g_WorldEventStatePtr == WORLD_EVENT_STATE_ACTIVE)
            event_active = GP2_ENUM_TRUE;
        if (event_active)
            return 1;
    } else if (check_mode == STAGE_PORTAL_MODE_E) {
        if (GP2_ENUM_BOOL(portal->sub->flags & STAGE_PORTAL_SUB_FLAG_DE))
            return 1;
    }
    return 0;
}
