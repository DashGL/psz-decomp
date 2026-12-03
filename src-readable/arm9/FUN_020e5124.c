// FUN_020e5124 - readable. matched: src/arm9/FUN_020e5124.c
/* Return 1 if the matchmaking control block pointer is NULL, else 0. */
#include "psz_upper_v4.h"

u32 DwcMatch_IsUninitialized(void)
{
    DwcMatchCtrl *ctrl = Upper4_DwcMatch_GetCtrl();
    if (!ctrl)
        return 1;
    return 0;
}
