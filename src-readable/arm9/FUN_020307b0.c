// FUN_020307b0 - readable. matched: src/arm9/FUN_020307b0.c
/* Return 1 if any assigned stage flag is set; return fallback when no flags are assigned. */
#include <psz_stage_v2.h>

s32 StageCond_EvalAnySet(StageCondDesc *cond)
{
    s32 any_checked = 0;
    s32 slot_idx;
    void *flag_svc = StageFlagSvc_GetInstance();
    s16 *id_list = cond->flag_ids;
    for (slot_idx = 0; slot_idx < STAGE_COND_ID_SLOTS; slot_idx++) {
        s32 flag_id = id_list[slot_idx];
        if (flag_id != STAGE_COND_ID_EMPTY) {
            s32 flag_val = 0;
            if (!StageFlagSvc_ReadFlag(flag_svc, &flag_val, flag_id))
                return 0;
            if (flag_val)
                return 1;
            any_checked = 1;
        }
    }
    if (any_checked)
        return 0;
    return cond->fallback;
}
