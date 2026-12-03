// FUN_020e50dc - readable. matched: src/arm9/FUN_020e50dc.c
/* Release matchmaking option buffers, option keys, evaluation state, and flags. */
#include "psz_upper_v6.h"

void DwcMatch_Shutdown(void)
{
    Upper6_DwcMatch_SetCtrl(0);
    if (g_DwcMatchGlobalsAlt.opt_buf) {
        Upper6_DwcMem_Free(DWC_MEM_TYPE_MATCH, g_DwcMatchGlobalsAlt.opt_buf, 0);
        g_DwcMatchGlobalsAlt.opt_buf = 0;
    }
    Upper6_DwcMatch_FreeAllOptKeys();
    if (g_DwcMatchGlobalsAlt.eval_ctrl) {
        Upper6_DwcMem_Free(DWC_MEM_TYPE_MATCH, g_DwcMatchGlobalsAlt.eval_ctrl, 0);
        g_DwcMatchGlobalsAlt.eval_ctrl = 0;
    }
    g_DwcMatchGlobalsAlt.eval_flag = 0;
    g_DwcMatchGlobalsAlt.eval_reset = 0;
}
