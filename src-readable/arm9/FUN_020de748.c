// FUN_020de748 - readable. matched: src/arm9/FUN_020de748.c
/* Zero and initialize a DWC HTTP work context, allocating its SSL context, receive buffer, and request buffer. */
#include "psz_upper_v9.h"

s32 DwcHttp_Create(DwcHttpWork *http, const DwcHttpParam *cfg)
{
    DwcMemAllocFn alloc_fn = cfg->alloc_fn;
    MI_CpuFill8(http, 0, DWC_HTTP_WORK_SIZE);
    http->sock_fd = -1;
    http->thread_state = -1;
    http->cfg = *cfg;
    http->ssl_ctx = alloc_fn(g_DwcHttpSslAllocTag, DWC_HTTP_SSL_CTX_SIZE);
    if (!http->ssl_ctx) {
        http->error = 1;
        return 1;
    }
    http->recv_buf = alloc_fn(g_DwcHttpRecvAllocTag, DWC_HTTP_RECV_BUF_SIZE);
    if (!http->recv_buf) {
        http->error = 1;
        return 1;
    }
    if (!DwcHttp_AllocBuffer(http, http->resp_buf, http->cfg.buf_size)) {
        http->error = 1;
        return 1;
    }
    if (!DwcHttp_ParseUrl(http, cfg->url)) {
        http->error = 1;
        return 1;
    }
    http->error = DwcHttp_InitRequestBuffer(http);
    if (!http->error)
        http->initialized = 0xff;
    return http->error;
}
