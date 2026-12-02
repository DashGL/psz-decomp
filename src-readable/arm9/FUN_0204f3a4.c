// FUN_0204f3a4 - readable. matched: src/arm9/FUN_0204f3a4.c
/* Flag the zone manager pending and immediately commit pending zone updates. */
#include <psz_stage_ext.h>

void StageZone_CommitPending(void)
{
    StageExt_ZoneMgrMarkPending();
    StageExt_ZoneMgrCommit();
}
