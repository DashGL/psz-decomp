// FUN_020e1b00 - readable. matched: src/arm9/FUN_020e1b00.c
/* Handle a GT2 peer connection closure: remove peer AID/slot, update QR2 counts, notify close callback, and reset if empty. */
#include "psz_arm9_final_d.h"

void FdDwcMain_OnGt2Closed(void *conn, int reason)
{
    int profile_id = 0;
    int is_server = 0;
    int is_connected, dwc_err, err_code;
    u8 aid;

    if (FdDwcMatch_IsShuttingDown())
        return;

    switch (reason) {
    case 0:
    case 1:
        dwc_err = 0;
        break;
    case 2:
    case 3:
        dwc_err = 6;
        err_code = -7600;
        break;
    case 4:
        err_code = -7601;
        dwc_err = 9;
        break;
    }

    if (dwc_err == 0) {
        FdDwcGt2ConnInfo *info = FdGt2_GetConnData(conn);
        if (!info)
            return;
        aid = info->aid;
        if (FdDwcMain_CntDat->aid_bitmap & (1 << aid))
            is_connected = 1;
        else
            is_connected = 0;
        FdDwcTrans_RemovePeer(aid);
        if ((FdDwcMain_CntDat->match_type == 2 && reason == 0) ||
            (FdDwcMain_CntDat->match_type == 3 && aid == 0))
            is_server = 1;
        profile_id = FdDwcMain_GetAidProfileId(aid);
        FdDwcMain_ConnTableDat[info->index] = 0;
        if (FdDwcMain_CntDat->connected_peers)
            FdDwcMain_CntDat->connected_peers--;
        if (FdDwcMain_CntDat->qr2_num_entry)
            FdDwcMain_CntDat->qr2_num_entry--;
    }

    if (!FdDwcMain_CntDat->is_host && FdDwcMain_CntDat->state == 6 && !is_connected) {
        if (FdDwcMain_CntDat->match_type == 2 && dwc_err == 0) {
            FdDwcMatch_NotifyAllConnected();
            FdDwcMatch_NotifyClose(profile_id);
            return;
        }
        return;
    }

    if (FdDwcMatch_CheckCloseErr(dwc_err, err_code, profile_id))
        return;
    if (dwc_err) {
        FdDwcErr_Set(dwc_err, err_code - 80000);
        return;
    }

    if (!FdDwcMain_CntDat->is_host && (FdDwcMain_CntDat->match_type == 2 || FdDwcMain_CntDat->match_type == 3)) {
        if (FdDwcMain_CntDat->match_profile_ids[FdDwcMain_CntDat->connected_peers + 2]) {
            FdDwcMain_CntDat->match_aids[FdDwcMain_CntDat->connected_peers + 1] =
                FdDwcMain_CntDat->match_aids[FdDwcMain_CntDat->connected_peers + 2];
            FdDwcMatch_ShiftPeerList(FdDwcMain_CntDat->connected_peers + 1, FdDwcMain_CntDat->connected_peers + 3);
        }
    }

    if (FdDwcMain_CntDat->match_type == 2) {
        if (!FdDwcMain_CntDat->is_host)
            FdDwcMatch_NotifyAllConnected();
        else if (FdDwcMain_CntDat->connected_peers == 0)
            FdDwcFriend_SetStatusString(1, FdDwcMain_StatusOnlineDat, 0);
    } else if (FdDwcMain_CntDat->connected_peers == 0)
        FdDwcFriend_SetStatusString(1, FdDwcMain_StatusOnlineDat, 0);

    if (FdDwcMain_CntDat->match_type == 0 || FdDwcMain_CntDat->match_type == 1) {
        FdDwcMain_CntDat->qr2_max_entry = FdDwcMain_CntDat->qr2_num_entry;
        FdQr2_SendStateChanged(FdDwcMain_CntDat->qr2_rec);
    }

    if (FdDwcMain_CntDat->close_cb && is_connected)
        FdDwcMain_CntDat->close_cb(dwc_err, FD_SELECT_BOOL(reason == 0), is_server, aid,
                                   FdDwcFriend_GetIndex(profile_id), FdDwcMain_CntDat->close_cb_param);

    if ((FdDwcMain_CntDat->is_host || FdDwcMain_CntDat->match_type != 2) && FdDwcMain_CntDat->connected_peers == 0) {
        FdDwcMatch_Shutdown();
        FdDwcMatch_ClearState();
        FdDwcMain_SetState(3);
    }
}
