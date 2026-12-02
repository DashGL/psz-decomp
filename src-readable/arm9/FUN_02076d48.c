// FUN_02076d48 - readable. matched: src/arm9/FUN_02076d48.c
/* Return the interaction radius for a stage portal based on its descriptor kind. */
#include <psz_action_ui.h>

u32 StagePortalObj_GetInteractRadius(StagePortalObj *portal)
{
    StageKindDesc *kind_desc = portal->kind_desc;

    if (kind_desc->kind_id == STAGE_PORTAL_KIND_COMPACT)
        return STAGE_PORTAL_RADIUS_COMPACT;
    return STAGE_PORTAL_RADIUS_DEFAULT;
}
