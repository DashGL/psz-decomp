// FUN_020decec - readable. matched: src/arm9/FUN_020decec.c
/* Free all headers, buffers, and low-level transfer buffers owned by a DwcHttpWork and zero it. */
#include "psz_upper_v8.h"

void DwcHttp_Destroy(DwcHttpWork *http)
{
    void (*free_fn)(const char *, void *, s32) = http->free_fn;
    if (http) {
        DwcHttp_FreeHeaders(http, http->headers, DWC_HTTP_HEADER_SLOTS);
        DwcHttp_FreeBuffer(http, &http->recv_buf);
        DwcHttp_FreeBuffer(http, &http->send_buf);
        if (http->low_recv_buf) {
            free_fn(g_DwcHttpFreeLowRecvTag, http->low_recv_buf, 0);
            http->low_recv_buf = 0;
        }
        if (http->low_send_buf) {
            free_fn(g_DwcHttpFreeLowSendTag, http->low_send_buf, 0);
            http->low_send_buf = 0;
        }
        Upper8_MiCpuFill8(http, 0, DWC_HTTP_WORK_SIZE);
    }
}
