// FUN_02035d04 - readable. matched: src/arm9/FUN_02035d04.c
/* Read signed configuration byte 1 from the stage actor's data holder. */
#include <psz_stage_col.h>

s32 StageActor_GetConfigByte1(StageActor *actor)
{
    return actor->data_holder->config->byte1;
}
