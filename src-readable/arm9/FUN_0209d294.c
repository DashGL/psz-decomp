// FUN_0209d294 - readable. matched: src/arm9/FUN_0209d294.c
/* Evaluate switch trigger and network state conditions for check_mode [0..3]. */
#include <psz_world_fx.h>

s32 StageSwitchObj_CheckCondition(StageSwitchObj *switch_obj, s32 check_mode)
{
    if (check_mode == 0) {
        if (StageObjChild_IsReady(&switch_obj->trigger_a))
            return 1;
    } else if (check_mode == 1) {
        if (WORLDFX_FLAG_ENUM_TEST(switch_obj->net_owner->flags, STAGE_NET_FLAG_HOST))
            return 1;
    } else if (check_mode == 2) {
        if (switch_obj->sync_flags & STAGE_SWITCH_SYNC_FLAG_DONE)
            return 1;
    } else if (check_mode == 3) {
        if (StageObjChild_IsReady(&switch_obj->trigger_b))
            return 1;
    }
    return 0;
}
