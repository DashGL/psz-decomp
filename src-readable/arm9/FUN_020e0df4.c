// FUN_020e0df4 - readable. matched: src/arm9/FUN_020e0df4.c
/* Shut down all active DWC FriendsMatch subsystems (QR2, SB, GP, GT2, login, friend, match, transport) and clear the control ptr. */
#include "psz_arm9_final_d.h"

void FdDwcMain_ShutdownFriendsMatch(void)
{
    if (FdDwcMain_CntDat) {
        if (FdDwcMain_CntDat->qr2_rec) {
            FdQr2_Shutdown(FdDwcMain_CntDat->qr2_rec);
            FdDwcMain_CntDat->qr2_rec = 0;
        }
        FdDwcMain_CntDat->qr2_shutdown_flag = 0;
        if (FdDwcMain_CntDat->sb_handle) {
            FdSb_Free(FdDwcMain_CntDat->sb_handle);
            FdDwcMain_CntDat->sb_handle = 0;
        }
        FdDwcMatch_Shutdown();
        FdDwcFriend_CleanupGhttp();
        FdGhttp_Cleanup();
        FdDwcFriend_CleanupMisc();
        if (FdDwcMain_CntDat->gp_conn) {
            FdGp_SetCallback(&FdDwcMain_CntDat->gp_conn, 0, 0, 0);
            FdGp_SetCallback(&FdDwcMain_CntDat->gp_conn, 3, 0, 0);
            FdGp_SetCallback(&FdDwcMain_CntDat->gp_conn, 1, 0, 0);
            FdGp_SetCallback(&FdDwcMain_CntDat->gp_conn, 2, 0, 0);
            FdGp_Disconnect(&FdDwcMain_CntDat->gp_conn);
            FdGp_Destroy(&FdDwcMain_CntDat->gp_conn);
            FdDwcMain_CntDat->gp_conn = 0;
        }
        FdDwcLogin_Shutdown();
        FdDwcFriend_Shutdown();
        FdDwcMatch_CleanupAll();
        FdDwcTrans_Shutdown();
        if (FdDwcMain_CntDat->gt2_sock) {
            FdGt2_CloseSocket(FdDwcMain_CntDat->gt2_sock);
            FdDwcMain_CntDat->gt2_sock = 0;
        }
        FdDwcMain_CntDat = 0;
    }
}
