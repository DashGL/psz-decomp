// FUN_020e1d74 - readable. matched: src/arm9/FUN_020e1d74.c
/* Record a fatal GT2 socket error, latch DWC fatal status, and clear the socket handle. */
#include "psz_upper_v4.h"

void DwcMain_OnSocketError(void *socket)
{
    Upper4_Gt2_GetSocketHandle(socket);
    g_DwcMainGlobals.last_sock_err = Upper4_GsSocket_GetLastError();
    DwcError_Set(DWC_ERROR_FATAL, DWC_ERR_SOCKET_FATAL);
    g_DwcMainGlobals.ctrl->gt2_socket = 0;
}
