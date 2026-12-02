// FUN_0204f464 - readable. matched: src/arm9/FUN_0204f464.c
/* Return 1 when the current stage ID in MagStage_GetInfo is valid (< 255). */
#include <psz_combat.h>

s32 MagMgr_IsStageActive(void)
{
    MagStageInfo *stage_info = MagStage_GetInfo();
    s32 is_active = 0;
    s32 stage_id = stage_info->stage_id;

    if (stage_id < MAG_STAGE_ID_INVALID)
        is_active = 1;
    return is_active;
}
