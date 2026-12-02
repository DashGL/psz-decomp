// FUN_020334b0 - readable. matched: src/arm9/FUN_020334b0.c
/* Forward stage land-table shutdown to LandTable_ShutdownNoOp. */
#include <psz_stage_col.h>

void LandTable_ShutdownWrapper(void)
{
    LandTable_ShutdownNoOp();
}
