// FUN_020b7bf8 - readable. matched: src/arm9/FUN_020b7bf8.c
/* Return 1 if the target unit's kind tag appears in the 3-entry Group B tag table. */
#include <psz_engine_v2.h>

s32 TargetUnit_IsGroupBTag(TargetUnit *unit)
{
    s32 kind_val = (*unit->kind_ref)->kind_tag;
    u32 tbl_idx;

    for (tbl_idx = 0; tbl_idx < TARGET_GROUP_B_COUNT; tbl_idx++)
        if (kind_val == g_TargetGroupBTags[tbl_idx])
            return 1;
    return 0;
}
