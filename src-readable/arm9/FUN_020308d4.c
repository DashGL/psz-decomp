// FUN_020308d4 - readable. matched: src/arm9/FUN_020308d4.c
/* Allocate a 41-column area flag table buffer for positive row counts and reset its data. */
#include <psz_stage_ext.h>

void AreaFlagTable_Allocate(AreaFlagTableExt *flag_table, s32 row_count)
{
    if (row_count > 0) {
        flag_table->row_count = row_count;
        flag_table->buffer = StageExt_NewArray(STAGE_AREA_FLAG_COL_STRIDE * flag_table->row_count, 1, 0, 0, 0);
        StageExt_AreaFlagReset(flag_table);
    }
}
