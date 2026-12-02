// FUN_0203779c - readable. matched: src/arm9/FUN_0203779c.c
/* Construct a stage state host (secondary ctor), allocate its state child, and clear score buckets. */
#include <psz_stage_v4.h>

StageStateHostV4 *StageStateHost_CtorB(StageStateHostV4 *host)
{
    StageStateChildV4 *child_obj;
    STAGE_V4_ASSIGN_VTABLE(host->vtable, g_StageStateHostVtableV4);
    host->owner = 0;
    host->active_state = 0;
    host->pending_state = 0;
    host->child_state = 0;
    host->tail_word = 0;
    child_obj = psz_new(STAGE_STATE_CHILD_SIZE);
    if (child_obj)
        child_obj = StageStateChild_Ctor(child_obj);
    host->child_state = child_obj;
    PartyScore_ClearV4(&host->score_primary);
    PartyScore_ClearV4(&host->score_secondary);
    return host;
}
