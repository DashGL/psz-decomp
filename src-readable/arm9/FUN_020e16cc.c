// FUN_020e16cc - readable. matched: src/arm9/FUN_020e16cc.c
/* Return 1 if any active slot in the DWC connection table matches the target AID. */
#include "psz_upper_v4.h"

s32 DwcConn_HasAid(s32 target_aid)
{
    s32 index;
    for (index = 0; index < DWC_CONN_MAX_SLOTS; index++)
        if (g_DwcConnTable[index] && Upper4_Gt2_GetConnInfo(g_DwcConnTable[index])->aid == target_aid)
            return 1;
    return 0;
}
