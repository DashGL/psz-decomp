// FUN_020d8cf0 - readable. matched: src/arm9/FUN_020d8cf0.c
/* Compare two SBServer pointers by the active floating-point sort key with tie-breaking. */
#include "psz_upper_v8.h"

s32 Sb_CompareServersFloat(SbServer *const *lhs_ptr, SbServer *const *rhs_ptr)
{
    SbServer *lhs = *lhs_ptr;
    SbServer *rhs = *rhs_ptr;
    SbServerList *slist = g_SbSortList;
    double val_lhs = Sb_ServerGetDoubleValue(lhs, slist->sort_key, 0.0);
    double val_rhs = Sb_ServerGetDoubleValue(rhs, slist->sort_key, 0.0);
    double delta = val_lhs - val_rhs;
    if (!(UPPER8_TO_FLOAT(delta) > 0.0f) && !(UPPER8_TO_FLOAT(delta) < 0.0f))
        return Sb_CompareServersDefault(lhs, rhs);
    if (!g_SbSortList->sort_ascending)
        delta = -delta;
    if (UPPER8_TO_FLOAT(delta) > 0.0f)
        return 1;
    if (UPPER8_TO_FLOAT(delta) < 0.0f)
        return -1;
    return 0;
}
