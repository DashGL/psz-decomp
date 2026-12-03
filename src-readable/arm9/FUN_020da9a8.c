// FUN_020da9a8 - readable. matched: src/arm9/FUN_020da9a8.c
/* Translate the internal DWC AC state code into the public connection status enum. */
#include "psz_upper_v8.h"

s32 DwcAc_GetStatus(void)
{
    u32 state = DwcAc_GetState();
    if (state <= 1)
        return 0;
    if (state < 7)
        return 1;
    if (state == 9)
        return 4;
    if (state < 10)
        return 2;
    if (state == 11)
        return 4;
    if (state < 16)
        return 3;
    if (state == 16)
        return 5;
    if (state == 17)
        return 4;
    return DwcAc_GetErrorStatus();
}
