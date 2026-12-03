// FUN_020e1508 - readable. matched: src/arm9/FUN_020e1508.c
/* Return nonzero if the given AID is present in the mesh bitmap and connection table. */
#include "psz_upper_v4.h"

s32 DwcMain_IsValidAid(s32 aid)
{
    if (!g_DwcMainGlobals.ctrl)
        return 0;
    if (g_DwcMainGlobals.ctrl->aid_bitmap & (1 << aid))
        return DwcConn_HasAid(aid);
    return 0;
}
