// FUN_02037750 - readable. matched: src/arm9/FUN_02037750.c
/* Read signed configuration byte 0 from the stage actor's data holder. */
#include <psz_stage_col.h>

s32 StageActor_GetConfigByte0(StageActor *actor)
{
    return actor->data_holder->config->byte0;
}
