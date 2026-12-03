// FUN_020d5c90 - readable. matched: src/arm9/FUN_020d5c90.c
/* Advance NAT detection on a probe socket, invoking the detection callback and closing sockets when done. */
#include "psz_upper_v9.h"

s32 NatNeg_ThinkDetection(s32 sock)
{
    s32 pending = 1;
    if (sock != NN_SOCK_INVALID) {
        if (UPPER9_TO_U32(Gs_CurrentTime() - g_NatNegGlobals.detect_start_time) < NN_DETECT_TIMEOUT_MS)
            pending = NatNeg_ProcessDetectPkt(sock, &g_NatNegDetectData);
        else
            pending = 0;
        if (!pending) {
            s32 ok = NatNeg_FinishDetect(&g_NatNegDetectData);
            g_NatNegGlobals.detect_cb(ok, g_NatNegDetectData);
            g_NatNegNatState.nat_type = g_NatNegDetectResult.nat_type;
            g_NatNegGlobals.nat_mapping = g_NatNegDetectResult.nat_mapping;
            if (g_NatNegNatState.detect_sock1 != NN_SOCK_INVALID)
                Gs_CloseSocket(g_NatNegNatState.detect_sock1);
            g_NatNegNatState.detect_sock1 = NN_SOCK_INVALID;
            if (g_NatNegNatState.detect_sock2 != NN_SOCK_INVALID)
                Gs_CloseSocket(g_NatNegNatState.detect_sock2);
            g_NatNegNatState.detect_sock2 = NN_SOCK_INVALID;
        }
    }
    return pending;
}
