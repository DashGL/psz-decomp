// FUN_020e14cc - readable. matched: src/arm9/FUN_020e14cc.c
/* Write the active AID list pointer to out_list and return the participant count. */
#include "psz_upper_v4.h"

u32 DwcMain_GetAidList(void **out_list)
{
    DwcMainWork *work = g_DwcMainGlobals.ctrl;
    if (!work)
        return 0;
    *out_list = UPPER4_AID_LIST_PTR(work);
    work = g_DwcMainGlobals.ctrl;
    if (work->match_mode == DWC_MATCH_MODE_SERVER_A || work->match_mode == DWC_MATCH_MODE_SERVER_B)
        return Upper4_DwcMatch_GetClientAids(out_list);
    return DwcMatch_GetAidListPtr(out_list);
}
