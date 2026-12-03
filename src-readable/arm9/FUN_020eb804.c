// FUN_020eb804 - readable. matched: src/arm9/FUN_020eb804.c
/* Static initializer: initialize stage position tuple D and stage action tag parameters. */
#include "psz_upper_v4.h"

void StaticInit_StagePosAndActionTag(void)
{
    Upper4_StagePosTuple_InitY(g_StaticStagePosTupleD, STATIC_FX_VAL_6144);
    Upper4_StageActionTag_Init(g_StaticStageActionTag, STATIC_ACTION_TAG_PARAM, STATIC_ACTION_TAG_PARAM);
}
