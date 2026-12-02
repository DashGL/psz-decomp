// FUN_020c0ca8 - readable. matched: src/arm9/FUN_020c0ca8.c
/* Prepare friend-exchange state and export the local player's DWC exchange token. */
#include <psz_engine_v3.h>

void FriendMgr_ExportExchangeToken(void *out_token)
{
    FriendDwc_PrepareExport();
    DWC_CreateExchangeToken(g_FriendDwcUserData, out_token);
}
