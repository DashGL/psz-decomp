// FUN_020348d0 - readable. matched: src/arm9/FUN_020348d0.c
/* Read a stage collision material ID by index in [0, 2], returning 0xffff if out of range. */
#include <psz_stage_ext.h>

u32 StageColMat_GetId(StageColMatTable *mat_table, u32 mat_idx)
{
    if (mat_idx < STAGE_COL_MAT_SLOT_COUNT)
        return mat_table->mat_ids[mat_idx];
    return STAGE_EXT_U16_NONE;
}
