// FUN_02097200 - readable. matched: src/arm9/FUN_02097200.c
/* Evaluate NPC target distance against a clamped follow band and update approach/retreat movement state. */
#include <psz_ui_v7.h>

#ifdef __cplusplus
extern "C" {
#endif

s32 NpcAi_UpdateFollowRange(NpcFollowCtrl *ctrl, s32 *max_range)
{
    NpcFxVal min_band;
    s32 cmp_res;

    if (ctrl->follow_mode != NPC_AI_MODE_FOLLOW_BAND)
        cmp_res = NpcAi_EvalBandDistance(ctrl, UIV7_FX_ZERO_REF(), max_range);
    else {
        if (!(g_NpcRangeInitFlags[0] & 1)) {
            g_NpcRangeBounds[3].raw = NPC_AI_MAX_DIST_FX;
            g_NpcRangeInitFlags[0] |= 1;
        }
        if (!(g_NpcRangeInitFlags[2] & 1)) {
            g_NpcRangeBounds[2].raw = NPC_AI_MIN_DIST_FX;
            g_NpcRangeInitFlags[2] |= 1;
        }
        min_band.raw = *max_range >> 1;
        if (NpcCmd_IsBusy(ctrl->cmd_handle, 0))
            min_band = UIV7_FX_ZERO_VAL();
        else if (min_band <= g_NpcRangeBounds[2])
            min_band = UIV7_FX_ZERO_VAL();
        else if (min_band > g_NpcRangeBounds[3])
            min_band = g_NpcRangeBounds[3];
        cmp_res = NpcAi_EvalBandDistance(ctrl, &min_band, max_range);
    }
    if (cmp_res > 0) {
        s32 prev_param = ctrl->move_param;
        ctrl->move_state = NPC_AI_STATE_APPROACH;
        ctrl->move_param = prev_param;
    } else if (cmp_res < 0) {
        s32 prev_param = ctrl->move_param;
        ctrl->move_state = NPC_AI_STATE_RETREAT;
        ctrl->move_param = prev_param;
    }
    return UIV7_IS_NONZERO(cmp_res);
}

#ifdef __cplusplus
}
#endif
