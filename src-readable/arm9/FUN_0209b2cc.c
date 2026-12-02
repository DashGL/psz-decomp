// FUN_0209b2cc - readable. matched: src/arm9/FUN_0209b2cc.c
/* Evaluate trap trigger and network ownership conditions for check_mode [0..5]. */
#include <psz_world_fx.h>

s32 StageTrapObj_CheckCondition(StageTrapObj *trap_obj, s32 check_mode)
{
    if (check_mode == 0) {
        if (StageObjChild_IsReady(&trap_obj->trigger_a))
            return 1;
    } else if (check_mode == 1) {
        if (StageObjChild_IsReady(&trap_obj->trigger_b))
            return 1;
    } else if (check_mode == 2) {
        if (WORLDFX_FLAG_ENUM_TEST(trap_obj->net_owner->flags, STAGE_NET_FLAG_HOST))
            return 1;
    } else if (check_mode == 3) {
        if (trap_obj->sync_flags & STAGE_TRAP_SYNC_FLAG_ACTIVE)
            return 1;
    } else if (check_mode == 4) {
        if (WORLDFX_FLAG_ENUM_TEST(trap_obj->net_owner->flags, STAGE_NET_FLAG_LOCKED))
            return 1;
    } else if (check_mode == 5) {
        if (trap_obj->sync_flags & STAGE_TRAP_SYNC_FLAG_ALT)
            return 1;
    }
    return 0;
}
