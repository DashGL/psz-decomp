// FUN_020ddc48 - readable. matched: src/arm9/FUN_020ddc48.c
/* Configure the NAS HTTP client, build the authentication POST payload, and launch the HTTP worker thread. */
#include "psz_upper_v9.h"

s32 DwcAuth_StartHttpRequest(s32 refresh_device_info)
{
    DwcAuthWork *work;
    s32 cur_prio;
    if (Upper9_StrCmp(g_DwcAuthHttpParam.url, g_DwcAuthDefaultUrl))
        g_DwcAuthHttpParam.use_ssl = 1;
    work = g_DwcAuthGlobal.work;
    g_DwcAuthHttpParam.alloc_fn = work->cfg.alloc_fn;
    g_DwcAuthHttpParam.free_fn = work->cfg.free_fn;
    if (DwcHttp_Create(work->http, &g_DwcAuthHttpParamRef))
        return DWC_AUTH_ERR_START;
    if (refresh_device_info == 1)
        Dwc_ReadDeviceInfo(g_DwcAuthDeviceInfoBuf);
    work = g_DwcAuthGlobal.work;
    g_DwcAuthGlobal.work->last_error = DwcAuth_BuildPostBody(work->http, work->cfg.gsbrcd, work->cfg.ingamesn);
    work = g_DwcAuthGlobal.work;
    if (work->last_error)
        return DWC_AUTH_ERR_START;
    if (DwcHttp_PrepareRequest(work->http))
        return DWC_AUTH_ERR_START;
    cur_prio = Upper9_OsGetThreadPriority(g_OsThreadState[1]);
    DwcHttp_StartThread(g_DwcAuthGlobal.work->http, cur_prio - 1);
    return 0;
}
