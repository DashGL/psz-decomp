// FUN_020a1a8c - readable. matched: src/arm9/FUN_020a1a8c.c
/* Return the interaction radius for a stage portal depending on whether it is active. */
#include <psz_hud_sys.h>

u32 StagePortalObj_GetRadius(const StagePortalObj *portal)
{
    if (portal->active_flag)
        return STAGE_PORTAL_RADIUS_ACTIVE;
    return STAGE_PORTAL_RADIUS_IDLE;
}
