// FUN_020e4fac - readable. matched: src/arm9/FUN_020e4fac.c
/* Write the matchmaking AID array pointer to out_list and return host_count + 1. */
#include "psz_upper_v4.h"

u32 DwcMatch_GetAidListPtr(void **out_list)
{
    if (!Upper4_DwcMatch_GetCtrl())
        return 0;
    *out_list = Upper4_DwcMatch_GetCtrl()->aid_list;
    return Upper4_DwcMatch_GetCtrl()->host_count + 1;
}
