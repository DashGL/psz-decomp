// FUN_020c2cd0 - readable. matched: src/arm9/FUN_020c2cd0.c
/* Clear all three header words of a BgLayerData descriptor. */
#include <psz_engine_ext.h>

void BgLayer_ZeroHeader(BgLayerData *data)
{
    data->header_b = 0;
    data->header_c = 0;
    data->header_a = 0;
}
