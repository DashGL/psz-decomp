// FUN_020e143c - readable. matched: src/arm9/FUN_020e143c.c
/* Close the GT2 connection for the specified peer AID when in matching/connected state. */
#include "psz_upper_v6.h"

s32 DwcMain_CloseConnectionByAid(s32 target_aid)
{
    if (g_DwcMainWorkAlt == 0 || Upper6_DwcError_HasError(g_DwcMainWorkAlt)
        || (g_DwcMainWorkAlt->state != DWC_STATE_MATCHING && g_DwcMainWorkAlt->state != DWC_STATE_CONNECTED))
        return -1;
    {
        u32 gt2_conn = DwcConn_GetByAid(target_aid);
        if (gt2_conn == 0)
            return -2;
        Upper6_Gt2_CloseConnection(gt2_conn);
    }
    return 0;
}
