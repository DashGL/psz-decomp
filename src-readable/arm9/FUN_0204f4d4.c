// FUN_0204f4d4 - readable. matched: src/arm9/FUN_0204f4d4.c
/* Read the Mag stage selector byte and apply it to the global stage info. */
#include <psz_stage_v3.h>

void MagMgr_SyncSelector(void)
{
    MagStageInfoV3 *stage_src = MagStage_GetInfoV3();
    MagStageInfoV3 *stage_dst = MagStage_GetInfoV3();
    MagStage_ApplySelectorV3(stage_dst, stage_src->selector);
}
