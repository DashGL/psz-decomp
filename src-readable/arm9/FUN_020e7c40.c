// FUN_020e7c40 - readable. matched: src/arm9/FUN_020e7c40.c
/* Close all GT2 connections on the matchmaking socket while flagging close_state. */
#include "psz_upper_v4.h"

void DwcMatch_CloseAllConnections(void)
{
    Upper4_DwcMatch_GetCtrl()->close_state = DWC_MATCH_CLOSE_STATE_ACTIVE;
    Upper4_Gt2_CloseAllConnections(*Upper4_DwcMatch_GetCtrl()->gt2_socket_ptr);
    Upper4_DwcMatch_GetCtrl()->close_state = 0;
}
