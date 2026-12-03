// FUN_020e36d8 - readable. matched: src/arm9/FUN_020e36d8.c
/* Configure a DWC matchmaking option (minimum-complete timeout or server-client connect block). */
#include "psz_upper_v9.h"

s32 DwcMatch_SetOption(s32 opt_type, const DwcMatchOptMinComplete *opt_in)
{
    u64 tick;
    DwcMatchOptMinComplete *rec;
    if (!DwcMatch_GetControl())
        return 1;
    if (!opt_in)
        return 3;
    switch (opt_type) {
    case DWC_MATCH_OPT_MIN_COMPLETE:
        if (DwcMatch_GetControl()->match_state == DWC_MATCH_OPT_STATE_CLIENT_WAIT)
            return 1;
        if (opt_in->valid && opt_in->min_entry <= 1)
            return 3;
        rec = g_DwcMatchOptGlobal.min_complete;
        if (!rec) {
            rec = Dwc_Alloc(DWC_MATCH_ALLOC_TYPE, DWC_MATCH_OPT_REC_SIZE);
            g_DwcMatchOptGlobal.min_complete = rec;
            if (!rec)
                return 4;
        }
        rec->valid = opt_in->valid;
        g_DwcMatchOptGlobal.min_complete->min_entry = opt_in->min_entry;
        g_DwcMatchOptGlobal.min_complete->_pad02[0] = 0;
        g_DwcMatchOptGlobal.min_complete->_pad02[1] = 0;
        g_DwcMatchOptGlobal.min_complete->timeout_ms = opt_in->timeout_ms;
        g_DwcMatchOptGlobal.min_complete->_unk08 = 0;
        g_DwcMatchOptGlobal.min_complete->_unk0c = 0;
        tick = Upper9_OsGetTick();
        g_DwcMatchOptGlobal.min_complete->start_tick = tick;
        tick = Upper9_OsGetTick();
        g_DwcMatchOptGlobal.min_complete->update_tick = tick;
        return 0;
    case DWC_MATCH_OPT_SC_CONNECT_BLOCK:
        if (UPPER9_DEREF_S32(opt_in))
            g_DwcMatchOptGlobal.sc_connect_block = 1;
        else
            g_DwcMatchOptGlobal.sc_connect_block = 0;
        g_DwcMatchOptGlobal.sc_block_reset = 0;
        return 0;
    }
    return 2;
}
