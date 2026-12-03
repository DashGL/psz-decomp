// FUN_020dd9c4 - readable. matched: src/arm9/FUN_020dd9c4.c
/* Allocate and initialize the DWC NAS authentication work buffer and kick off the auth HTTP request. */
#include "psz_upper_v9.h"

s32 DwcAuth_Create(const DwcAuthParam *auth_cfg, DwcHttpWork *http_work)
{
    DwcMemAllocFn alloc_fn = auth_cfg->alloc_fn;
    DwcAuthWork *work;
    s32 err_code;
    if (UPPER9_AUTH_GLOBAL_VOL()->work)
        return DWC_AUTH_ERR_MEMORY;
    work = alloc_fn(g_DwcAuthAllocTag, DWC_AUTH_WORK_SIZE);
    UPPER9_AUTH_GLOBAL_VOL()->work = work;
    if (!work)
        return DWC_AUTH_ERR_MEMORY;
    MI_CpuFill8(work, 0, DWC_AUTH_WORK_SIZE);
    UPPER9_AUTH_GLOBAL_VOL()->work->http = http_work;
    UPPER9_AUTH_GLOBAL_VOL()->state = 0;
    MI_CpuFill8(&UPPER9_AUTH_GLOBAL_VOL()->work->result, 0, DWC_AUTH_RESULT_SIZE);
    UPPER9_AUTH_GLOBAL_VOL()->work->result.return_code = DWC_AUTH_ERR_INIT_CODE;
    work = UPPER9_AUTH_GLOBAL_VOL()->work;
    work->cfg = *auth_cfg;
    work->cfg.ingamesn_term = 0;
    UPPER9_AUTH_GLOBAL_VOL()->work->cfg.gsbrcd[11] = 0;
    UPPER9_AUTH_GLOBAL_VOL()->work->last_error = DwcAuth_StartHttpRequest(1);
    err_code = UPPER9_AUTH_GLOBAL_VOL()->work->last_error;
    if (!err_code) {
        UPPER9_AUTH_GLOBAL_VOL()->result_flag = 0;
        DwcAuth_StartThread();
        return 0;
    }
    return err_code;
}
