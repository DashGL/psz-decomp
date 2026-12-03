// FUN_0206327c - readable. matched: src/arm9/FUN_0206327c.c
/* Wireless Manager state-machine callback for a MultiBoot child station (scanning, connecting, and MP sync). */
#define FB_SELF_0206327C
#include "psz_arm9_final_b.h"

void MB_ChildWmCallback(u8 *packet)
{
    FbMbChildState *state = FB_MB_CHILD_STATE();
    FbMbScanRecord *recs;
    int wm_err;

    switch (FB_U16_AT(packet, 0)) {
    case 0:
        if (FB_U16_AT(packet, 2)) {
            state->cb(0x100, packet);
            return;
        }
        state->cb(0x15, packet);
        wm_err = FbWm_SetBeaconIndication(MB_ChildWmCallback, g_FbMbWmParams[3], g_FbMbWmParams[1], g_FbMbWmParams[0], g_FbMbWmParams[2]);
        FbMb_CheckWmResult(0x1d, wm_err);
        return;

    case 0x1d:
        if (FB_U16_AT(packet, 2)) {
            state->cb(0x100, packet);
            return;
        }
        g_FbMbGlobals.scan.scan_buf = state->scan_buf;
        if (!g_FbMbGlobals.scan.channel)
            g_FbMbGlobals.scan.channel = 1;
        if (!g_FbMbGlobals.scan.max_channel_time)
            g_FbMbGlobals.scan.max_channel_time = 200;
        g_FbMbGlobals.scan.bssid[0] = 0xff;
        g_FbMbGlobals.scan.bssid[1] = 0xff;
        g_FbMbGlobals.scan.bssid[2] = 0xff;
        g_FbMbGlobals.scan.bssid[3] = 0xff;
        g_FbMbGlobals.scan.bssid[4] = 0xff;
        g_FbMbGlobals.scan.bssid[5] = 0xff;
        state->scanning = 1;
        state->auto_chan = 1;
        wm_err = FbWm_StartScan(MB_ChildWmCallback, &g_FbMbGlobals.scan);
        FbMb_CheckWmResult(10, wm_err);
        return;

    case 10:
        if (FB_U16_AT(packet, 2)) {
            state->cb(0x100, packet);
            return;
        }
        switch (FB_U16_AT(packet, 8)) {
        case 3:
            return;
        case 5:
            recs = state->records;
            fb_mb_child_update_scan(state, packet, recs);
            state->cb(4, packet);
            if (!state->scanning)
                return;
            if (state->auto_chan && !FbMb_AdvanceScanChannel(&g_FbMbGlobals.scan))
                FbMb_ResetScanChannel();
            wm_err = FbWm_StartScan(MB_ChildWmCallback, &g_FbMbGlobals.scan);
            FbMb_CheckWmResult(10, wm_err);
            return;
        case 4:
            state->cb(5, packet);
            if (!state->scanning)
                return;
            if (state->auto_chan && !FbMb_AdvanceScanChannel(&g_FbMbGlobals.scan))
                FbMb_ResetScanChannel();
            wm_err = FbWm_StartScan(MB_ChildWmCallback, &g_FbMbGlobals.scan);
            FbMb_CheckWmResult(10, wm_err);
            return;
        default:
            state->cb(0x100, packet);
            return;
        }

    case 11:
        if (FB_U16_AT(packet, 2)) {
            state->cb(0x100, packet);
            return;
        }
        {
            void *target = FB_MB_VOL_CONNECT_TARGET(state);

            wm_err = FbWm_StartConnectEx(MB_ChildWmCallback, target, 0, 1, 0);
        }
        FbMb_CheckWmResult(12, wm_err);
        return;

    case 12:
        if (FB_U16_AT(packet, 2)) {
            state->count = 0;
            state->cb(11, packet);
            return;
        }
        switch (FB_U16_AT(packet, 8)) {
        case 6:
            state->connected_mask = 0;
            state->mp_started = 1;
            return;
        case 7:
            state->aid = FB_U16_AT(packet, 10);
            state->cb(6, packet);
            state->connected_mask = 1;
            if (FbWm_SetIndCallback(1, FbMb_ChildIndCallback, 0))
                return;
            {
                int one_val;

                wm_err = FbWm_StartMPEx(MB_ChildWmCallback, state->mp_recv_buf, state->recv_size, state->mp_buf, state->send_size, FB_U16(state->mp_freq ? 0 : (one_val = 1)), 0, 0, 0, 1, 1);
            }
            FbMb_CheckWmResult(14, wm_err);
            return;
        case 9:
            state->cb(10, packet);
            state->connected_mask = 0;
            state->mp_started = 0;
            return;
        case 26:
            return;
        default:
            state->cb(0x100, packet);
            return;
        }

    case 14:
        switch (FB_U16_AT(packet, 4)) {
        case 10:
            state->mp_started = 1;
            if (FbMb_IsMpReady())
                state->cb(25, 0);
            return;
        case 12:
            return;
        case 13:
            return;
        default:
            state->cb(0x100, packet);
            return;
        }

    case 15:
        state->mp_busy = 0;
        if (!FB_U16_AT(packet, 2))
            state->cb(8, packet);
        else if (FB_U16_AT(packet, 2) == 9)
            state->cb(41, packet);
        else
            state->cb(18, packet);
        if (!FB_MB_CHILD_STATE()->ending_flag)
            state->cb(25, 0);
        return;

    case 1:
        if (FB_U16_AT(packet, 2)) {
            state->ending_flag = 0;
            state->cb(0x100, packet);
            return;
        }
        state->connected_mask = 0;
        FB_MB_CHILD_STATE()->mp_started = 0;
        wm_err = FbWm_End(MB_ChildWmCallback);
        FbMb_CheckWmResult(2, wm_err);
        return;

    case 2:
        if (FB_U16_AT(packet, 2)) {
            state->ending_flag = 0;
            state->cb(0x100, packet);
            return;
        }
        FbMb_OnWmEndDone(packet);
        return;

    case 21:
        if (FbMb_IsMpReady())
            state->cb(25, 0);
        return;

    case 128:
        switch (FB_U16_AT(packet, 4)) {
        case 22:
            FbOs_Terminate();
            break;
        case 23:
            break;
        }
        return;

    default:
        state->cb(0x100, packet);
        return;
    }
}
