// FUN_0209fc20 - readable. matched: src/arm9/FUN_0209fc20.c
/* Check whether the indexed WorldFxPortalObj child trigger [0..3] is ready. */
#include <psz_world_fx.h>

s32 WorldFxPortal_CheckTrigger(WorldFxPortalObj *portal, u32 trigger_idx)
{
    switch (trigger_idx) {
    case 0:
        if (StageObjChild_IsReady(&portal->trigger_0))
            return 1;
        break;
    case 2:
        if (StageObjChild_IsReady(&portal->trigger_1))
            return 1;
        break;
    case 1:
        if (StageObjChild_IsReady(&portal->trigger_2))
            return 1;
        break;
    case 3:
        if (StageObjChild_IsReady(&portal->trigger_3))
            return 1;
        break;
    }
    return 0;
}
