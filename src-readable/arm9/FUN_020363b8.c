// FUN_020363b8 - readable. matched: src/arm9/FUN_020363b8.c
/* Read the signed floor step-mode byte (+0x02) from the stage actor's config record. */
#include <psz_stage_col.h>

s32 StageActor_GetStepMode(StageActor *actor)
{
    return actor->data_holder->config->step_mode;
}
