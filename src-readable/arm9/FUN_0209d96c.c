// FUN_0209d96c - readable. matched: src/arm9/FUN_0209d96c.c
/* Evaluate gate trigger, host flag, and sync state conditions for check_mode [0..5]. */
#include <psz_world_fx.h>

s32 StageGateObj_CheckCondition(StageGateObj *gate_obj, s32 check_mode)
{
    if (check_mode == 0) {
        if (StageObjChild_IsReady(&gate_obj->trigger_a))
            return 1;
    } else if (check_mode == 1) {
        if (gate_obj->sync_flags & STAGE_GATE_SYNC_FLAG_OPEN)
            return 1;
    } else if (check_mode == 2) {
        if (WORLDFX_FLAG_ENUM_TEST(gate_obj->net_owner->flags, STAGE_NET_FLAG_HOST))
            return 1;
    } else if (check_mode == 3) {
        if (gate_obj->sync_flags & STAGE_GATE_SYNC_FLAG_ALT)
            return 1;
    } else if (check_mode == 4) {
        if (WORLDFX_FLAG_ENUM_ZERO(gate_obj->net_owner->flags, STAGE_NET_FLAG_HOST))
            return 1;
    } else if (check_mode == 5) {
        if (StageObjChild_IsReady(&gate_obj->trigger_b))
            return 1;
    }
    return 0;
}
