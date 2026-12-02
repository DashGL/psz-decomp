// FUN_02030900 - readable. matched: src/arm9/FUN_02030900.c
/* Free an area flag table's allocated data buffer, reset its count to zero, and return 0. */
#include <psz_stage_col.h>

u32 AreaFlagTable_Clear(AreaFlagBuffer *flag_buf)
{
    if (flag_buf->data_buf) {
        PSZ_FreeBuffer(flag_buf->data_buf);
        flag_buf->data_buf = 0;
    }
    flag_buf->count = 0;
    return 0;
}
