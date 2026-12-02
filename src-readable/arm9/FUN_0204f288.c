// FUN_0204f288 - readable. matched: src/arm9/FUN_0204f288.c
/* Mark field timers dirty, flag the zone manager pending, and commit pending zone updates. */
#include <psz_stage_ext.h>

void StageZone_FlushAllPending(void)
{
    StageExt_FieldTimerMarkDirty();
    StageExt_ZoneMgrMarkPending();
    StageExt_ZoneMgrCommit();
}
