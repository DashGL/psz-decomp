// FUN_020e0708 - readable. matched: src/arm9/FUN_020e0708.c
/* Start the WCM network layer using DWC allocator callbacks if inet is initialized. */
#include "psz_upper_v6.h"

void DwcInet_StartConnect(void)
{
    DwcInetStartCfg start_cfg;
    if (g_DwcInetGlobals.ctrl) {
        if (g_DwcInetGlobals.ctrl->state == DWC_INET_STATE_INIT) {
            MI_CpuFill8(&start_cfg, 0, sizeof(start_cfg));
            start_cfg.connect_kind = g_DwcInetGlobals.ctrl->connect_kind;
            start_cfg.init_flag = g_DwcInetGlobals.ctrl->init_flag;
            start_cfg.alloc_fn = UPPER6_INET_ALLOC_FN_WORD();
            start_cfg.free_fn = UPPER6_INET_FREE_FN_WORD();
            g_DwcInetGlobals.ctrl->state = DWC_INET_STATE_CONNECTING;
            if (Upper6_Wcm_InitAndStart(&start_cfg) == 0)
                Upper6_DwcError_Set(DWC_ERROR_FATAL, DWC_ECODE_INET_START_FAIL);
        }
    } else
        Upper6_DwcError_Set(DWC_ERROR_FATAL, DWC_ECODE_INET_START_FAIL);
}
