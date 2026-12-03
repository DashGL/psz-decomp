// FUN_020629b4 - readable. matched: src/arm9/FUN_020629b4.c
/* Wireless Manager state-machine callback for the MultiBoot parent host (startup, MP, beacons, and teardown). */
#include "psz_arm9_final_b.h"

void MB_ParentWmCallback(char *packet)
{
    u32 peer_idx, active_peers;
    int wm_err;

    switch (FB_U16_AT(packet, 0)) {
    case 0:
        if (FB_U16_AT(packet, 2)) {
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 256, packet);
            return;
        }
        FbMb_OnParentInitDone();
        return;
    case 29:
        if (FB_U16_AT(packet, 2)) {
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 256, packet);
            return;
        }
        wm_err = FbWm_SetParentParameter(MB_ParentWmCallback, g_FbMbGlobals.state);
        FbMb_CheckWmResult(7, wm_err);
        return;
    case 7:
        FB_MB_PARENT_CB(g_FbMbGlobals.state, 21, packet);
        wm_err = FbWm_SetLifeTime(MB_ParentWmCallback, 1);
        FbMb_CheckWmResult(25, wm_err);
        return;
    case 25:
        if (!FB_U16_AT(g_FbMbGlobals.state, 0x526)) {
            if (FB_U16_AT(packet, 2)) {
                FB_MB_PARENT_CB(g_FbMbGlobals.state, 256, packet);
                return;
            }
            wm_err = FbWm_StartParent(MB_ParentWmCallback, FB_U32_AT(g_FbMbWmParams, 12));
            FbMb_CheckWmResult(8, wm_err);
            return;
        }
        if (FB_U16_AT(packet, 2)) {
            FB_U16_AT(g_FbMbGlobals.state, 0x526) = 0;
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 256, packet);
            return;
        }
        FbMb_OnWmEndDone(packet);
        return;
    case 8:
        if (FB_U16_AT(packet, 2)) {
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 256, packet);
            return;
        }
        switch (FB_U16_AT(packet, 8)) {
        case 0:
            FB_U16_AT(g_FbMbGlobals.state, 0x52a) = 0;
            FB_U16_AT(g_FbMbGlobals.state, 0x528) = 0;
            return;
        case 7:
            if (FB_U16_AT(g_FbMbGlobals.state, 0x526) == 1)
                return;
            FB_U16_AT(g_FbMbGlobals.state, 0x52a) |= 1 << FB_U16_AT(packet, 16);
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 0, packet);
            if (!FB_U16_AT(g_FbMbGlobals.state, 0x528)) {
                if (!g_FbMbGlobals.work->mp_starting) {
                    u16 mp_freq;
                    char *st;

                    g_FbMbGlobals.work->mp_starting = 1;
                    mp_freq = FB_U16(FB_SELECT_BOOL(!FB_U16_AT(g_FbMbGlobals.state, 0x52c)));
                    st = FB_MB_VOL_PARENT_STATE();
                    wm_err = FbWm_StartMPEx(MB_ParentWmCallback, FB_U32_AT(st, 0x504), FB_U16_AT(st, 0x51a), st + 64, FB_U16_AT(st, 0x518), mp_freq, 0, 0, 0, 1, 1);
                    FbMb_CheckWmResult(14, wm_err);
                    return;
                }
            }
            if (FbMb_IsMpReady())
                FB_MB_PARENT_CB(g_FbMbGlobals.state, 25, 0);
            return;
        case 9:
            FB_U16_AT(g_FbMbGlobals.state, 0x52a) &= ~(1 << FB_U16_AT(packet, 16));
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 1, packet);
            return;
        case 2:
            if (FB_U16_AT(g_FbMbGlobals.state, 0x526) != 1)
                FB_MB_PARENT_CB(g_FbMbGlobals.state, 28, packet);
            return;
        case 26:
            return;
        default:
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 256, packet);
            return;
        }
    case 14:
        g_FbMbGlobals.work->mp_starting = 0;
        switch (FB_U16_AT(packet, 4)) {
        case 10:
            FB_U16_AT(g_FbMbGlobals.state, 0x528) = 1;
            if (!FB_U16_AT(g_FbMbGlobals.state, 0x526))
                FB_MB_PARENT_CB(g_FbMbGlobals.state, 25, 0);
            return;
        case 11:
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 3, FB_U32_AT(packet, 8));
            return;
        default:
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 256, packet);
            return;
        }
    case 15:
        if (g_FbMbGlobals.work->single_wait_flag) {
            active_peers = 0;
            for (peer_idx = 0; peer_idx < 15; peer_idx++) {
                if (g_FbMbGlobals.work->child_states[peer_idx]) {
                    ++active_peers;
                    if (active_peers >= 2)
                        break;
                }
            }
            if (active_peers == 1)
                FbOs_SpinWait(0x32c8);
        }
        FB_U8_AT(g_FbMbGlobals.state, 0x50c) = 0;
        if (!FB_U16_AT(packet, 2)) {
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 2, packet);
            if (!FB_U16_AT(g_FbMbGlobals.state, 0x526))
                FB_MB_PARENT_CB(g_FbMbGlobals.state, 25, 0);
            return;
        }
        if (FB_U16_AT(packet, 2) == 10) {
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 42, packet);
            return;
        }
        FB_MB_PARENT_CB(g_FbMbGlobals.state, 19, packet);
        if (!FB_U16_AT(g_FbMbGlobals.state, 0x526))
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 25, 0);
        return;
    case 1:
        if (!g_FbMbGlobals.work->reset_flag) {
            if (FB_U16_AT(packet, 2)) {
                FB_U16_AT(g_FbMbGlobals.state, 0x526) = 0;
                FB_MB_PARENT_CB(g_FbMbGlobals.state, 256, packet);
                return;
            }
            FB_U16_AT(g_FbMbGlobals.state, 0x52a) = 0;
            FB_U16_AT(g_FbMbGlobals.state, 0x528) = 0;
            wm_err = FbWm_End(MB_ParentWmCallback);
            FbMb_CheckWmResult(2, wm_err);
            return;
        }
        FbWm_SetIndCallback(1, 0, 0);
        FbWm_SetPortCallback(0);
        if (FB_U16_AT(packet, 2)) {
            FB_U16_AT(g_FbMbGlobals.state, 0x526) = 0;
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 256, packet);
            return;
        }
        wm_err = FbWm_SetLifeTime(MB_ParentWmCallback, 0);
        FbMb_CheckWmResult(25, wm_err);
        return;
    case 2:
        if (FB_U16_AT(packet, 2)) {
            FB_U16_AT(g_FbMbGlobals.state, 0x526) = 0;
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 256, packet);
            return;
        }
        FbMb_OnWmEndDone(packet);
        return;
    case 13:
        if (!FB_U16_AT(packet, 2))
            FB_U16_AT(g_FbMbGlobals.state, 0x52a) &= ~FB_U16_AT(packet, 10);
        return;
    case 128:
        switch (FB_U16_AT(packet, 4)) {
        case 16:
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 29, packet);
            return;
        case 17:
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 31, packet);
            return;
        case 18:
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 32, packet);
            return;
        case 19:
            FB_MB_PARENT_CB(g_FbMbGlobals.state, 33, packet);
            return;
        case 22:
            FbOs_Terminate();
            return;
        case 23:
            break;
        default:
            break;
        }
        break;
    default:
        FB_MB_PARENT_CB(g_FbMbGlobals.state, 256, packet);
        break;
    }
}
