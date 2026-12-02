// FUN_020c2d1c - readable. matched: src/arm9/FUN_020c2d1c.c
/* Return 1 if all three header words of a BgLayerData descriptor are non-zero (checked 0, 2, 1). */
#include <psz_engine_ext.h>

s32 BgLayerData_IsReady(BgLayerData *data)
{
    if (data->header_a && data->header_c && data->header_b)
        return 1;
    return 0;
}
