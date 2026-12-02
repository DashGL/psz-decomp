// FUN_0207fa78 - readable. matched: src/arm9/FUN_0207fa78.c
/* Return 1 when mode is 0, the trigger is ready, and its required stage flag is set. */
#include <psz_status.h>

int StageTrigger_CanActivate(StageTriggerObj *trigger, int mode)
{
    if (mode == 0 && trigger->ready &&
        StageFlagMgr_Check(g_StageFlagMgr, STAGE_TRIGGER_CHECK_CAT, 0,
                           trigger->meta->req_flag))
        return 1;
    return 0;
}
