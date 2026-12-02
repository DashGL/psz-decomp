// FUN_020bbbc4 - readable. matched: src/arm9/FUN_020bbbc4.c
/* Start an asynchronous local wireless disconnect and return 1 if accepted. */
#include <psz_engine_v4.h>

s32 WmTransport_StartDisconnect(void)
{
    if (WM_Disconnect(WmTransport_OnDisconnectCb) == WM_ERRCODE_OPERATING)
        return 1;
    return 0;
}
