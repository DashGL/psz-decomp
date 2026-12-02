// FUN_02050b8c - readable. matched: src/arm9/FUN_02050b8c.c
/* Return nonzero if the supplied ID matches the Mag manager's active Mag ID. */
#include <psz_gameplay_v2.h>

int MagMgr_MatchesId(MagMgrObj *mag_mgr, u32 candidate_id)
{
    return candidate_id == mag_mgr->mag_id;
}
