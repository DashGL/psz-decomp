// FUN_020e4a0c - readable. matched: src/arm9/FUN_020e4a0c.c
/* Reset the pending new-client AID to 0xff and clear its notification flag. */
#include "psz_upper_v4.h"

void DwcMatch_ResetNewClientSlot(void)
{
    Upper4_DwcMatch_GetCtrl()->new_client_aid = DWC_MATCH_NEW_CLIENT_NONE;
    Upper4_DwcMatch_GetCtrl()->new_client_flag = 0;
}
