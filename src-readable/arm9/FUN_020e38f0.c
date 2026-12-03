// FUN_020e38f0 - readable. matched: src/arm9/FUN_020e38f0.c
/* Initialize the DWC matchmaking QR2 server record with retries and register public-address, NatNeg, and client callbacks. */
#include "psz_arm9_final_d.h"

int FdDwcMatch_InitQr2(int profile_id)
{
    int attempt, status;

    if (FdDwcMatch_GetCnt()->qr2_rec)
        return 0;
    FdDwcMatch_GetCnt()->my_profile_id = profile_id;
    for (attempt = 0; attempt < 5; attempt++) {
        FdDwcMatchCnt *cnt_a = FdDwcMatch_GetCnt();
        u32 local_ip = FdGt2_GetLocalIp(*FdDwcMatch_GetCnt()->gt2_sock_ptr);
        u32 local_port = FdGt2_GetLocalPort(*FdDwcMatch_GetCnt()->gt2_sock_ptr);
        FdDwcMatchCnt *cnt_b = FdDwcMatch_GetCnt();
        status = FdQr2_InitInternal(FD_AS_PTR_AS(FdQr2Rec *, &cnt_a->qr2_rec), local_ip, local_port,
                                    cnt_b->game_name, FdDwcMatch_GetCnt()->secret_key, 1, 1,
                                    FD_FN_PTR(FdDwcMatch_Qr2ServerKeyCb), FD_FN_PTR(FdDwcMatch_Qr2PlayerKeyCb),
                                    FD_FN_PTR(FdDwcMatch_Qr2TeamKeyCb), FD_FN_PTR(FdDwcMatch_Qr2KeyListCb),
                                    FD_FN_PTR(FdDwcMatch_Qr2CountCb), FD_FN_PTR(FdDwcMatch_Qr2AddErrCb), 0);
        if (status == 0)
            break;
        FdQr2_Shutdown(FdDwcMatch_GetCnt()->qr2_rec);
        FdDwcMatch_GetCnt()->qr2_rec = 0;
        if (status != 3 || attempt == 4) {
            FdDwcMatch_HandleQr2Err(status);
            return status;
        }
    }
    FdDwcMatch_GetCnt()->qr2_retry = 0;
    FdDwcMatch_GetCnt()->qr2_port = 0;
    FdQr2_RegisterPublicAddrCb(FdDwcMatch_GetCnt()->qr2_rec, FD_FN_PTR(FdDwcMatch_Qr2PublicAddrCb));
    FdQr2_RegisterNatNegCb(FdDwcMatch_GetCnt()->qr2_rec, FD_FN_PTR(FdDwcMatch_Qr2NatNegCb));
    FdQr2_RegisterClientMsgCb(FdDwcMatch_GetCnt()->qr2_rec, FD_FN_PTR(FdDwcMatch_Qr2ClientMsgCb));
    FdQr2_SendStateChanged(FdDwcMatch_GetCnt()->qr2_rec);
    return status;
}
