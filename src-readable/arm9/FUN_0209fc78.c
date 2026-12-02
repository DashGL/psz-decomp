// FUN_0209fc78 - readable. matched: src/arm9/FUN_0209fc78.c
/* Handle portal event modes: emit enter/exit world events (0/1) or arm trigger_2 (2). */
#include <psz_world_fx.h>

void WorldFxPortal_HandleEvent(WorldFxPortalObj *portal, s32 event_mode)
{
    switch (event_mode) {
    case 0:
        if (!WorldEvent_IsBlocked()) {
            VecFx32 enter_pos = portal->pos;

            WorldFxPortal_EmitEvent(WORLDFX_PORTAL_EVENT_GROUP,
                                    WORLDFX_PORTAL_EVENT_ENTER, &enter_pos);
        }
        break;
    case 1:
        if (!WorldEvent_IsBlocked()) {
            VecFx32 exit_pos = portal->pos;

            WorldFxPortal_EmitEvent(WORLDFX_PORTAL_EVENT_GROUP,
                                    WORLDFX_PORTAL_EVENT_EXIT, &exit_pos);
        }
        break;
    case 2:
        if (!StageObjChild_IsReady(&portal->trigger_2))
            StageObjChild_Arm(&portal->trigger_2, 1, 0);
        break;
    }
}
