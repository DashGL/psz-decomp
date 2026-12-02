// FUN_02080e7c - readable. matched: src/arm9/FUN_02080e7c.c
/* Zero-fill the 15440-byte stage canvas buffer using MI_CpuFillFast. */
#include <psz_status.h>

void StageData_ClearBuffer(void *stage_buf)
{
    StageData_ZeroFast(stage_buf, STAGE_DATA_TOTAL_BYTES);
}
