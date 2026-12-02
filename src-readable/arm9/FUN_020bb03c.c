// FUN_020bb03c - readable. matched: src/arm9/FUN_020bb03c.c
/* Mark send_done on the global wireless session when the completion callback reports status 0. */
#include <psz_engine_v2.h>

void WmSession_OnSendComplete(s32 status_code)
{
    WmSession *session = g_WmSessionInst;

    if (session && status_code == 0)
        session->send_done = 1;
}
