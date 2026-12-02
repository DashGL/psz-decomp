// FUN_020306dc - readable. matched: src/arm9/FUN_020306dc.c
/* Default virtual readiness probe for stage objects; always returns 0. */
#include <psz_stage_col.h>

int StageObjBase_IsReadyDefault(void)
{
    return 0;
}
