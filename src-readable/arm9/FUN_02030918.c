// FUN_02030918 - readable. matched: src/arm9/FUN_02030918.c
/* Zero all 41-byte rows in an area flag bank and clear its active area selection. */
#include <psz_stage_v2.h>

void AreaFlagBank_Clear(AreaFlagBank *bank)
{
    if (bank->buffer)
        MI_CpuFill8(bank->buffer, 0, bank->row_count * AREA_FLAG_ROW_BYTES);
    bank->active_area = STAGE_V2_SENTINEL_NONE;
}
