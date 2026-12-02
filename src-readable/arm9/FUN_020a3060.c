// FUN_020a3060 - readable. matched: src/arm9/FUN_020a3060.c
/* Increment a multi-hit stage switch counter and broadcast a sync packet once the limit is met. */
#include <psz_hud_sys.h>

void StageMultiSwitch_OnHit(StageMultiSwitchObj *sw_obj)
{
    StageSwitchNetKey net_key;
    StageSwitchSyncPkt sync_pkt;
    u8 area_bits = *sw_obj->area_flag_ptr;

    if (Hud_BoolEnum(area_bits & STAGE_AREA_FLAG_BIT3) == 0 &&
        Hud_BoolEnum(area_bits & STAGE_AREA_FLAG_BIT2) == 0 &&
        !(sw_obj->state_bits & STAGE_SWITCH_DONE_BIT)) {
        ++sw_obj->hit_count;
        if (sw_obj->hit_count >= sw_obj->hit_limit) {
            StageObj_GetNetKey(&net_key, sw_obj);
            StageNetSync_BuildSwitchPkt(&sync_pkt, &net_key, StageChildTrigger_GetArg(sw_obj), 2);
            NetSession_SendSwitchPkt(&sync_pkt);
            sw_obj->state_bits |= STAGE_SWITCH_DONE_BIT;
        }
    }
}
