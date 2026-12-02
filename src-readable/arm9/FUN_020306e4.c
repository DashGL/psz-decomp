// FUN_020306e4 - readable. matched: src/arm9/FUN_020306e4.c
/* Initialize a stage condition descriptor with its flag list, fallback result, and mode. */
#include <psz_stage_v2.h>

StageCondDesc *StageCond_Init(StageCondDesc *cond, s16 *flag_ids, s32 selector, u32 fallback)
{
    cond->flag_ids = flag_ids;
    cond->mode = 0;
    cond->fallback = fallback;
    StageCond_SelectMode(cond, selector);
    return cond;
}
