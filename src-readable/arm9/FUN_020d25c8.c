// FUN_020d25c8 - readable. matched: src/arm9/FUN_020d25c8.c
/* Fail all pending persistent-storage callbacks in reverse order and free the callback array. */
#include "psz_upper_v8.h"

void Gstats_AbortAllCallbacks(void)
{
    GstatsAbortMsg decoded_msg;
    GstatsAbortMsg encoded_tpl;
    if (g_GstatsState.persist_callbacks) {
        s32 cb_idx = Gs_ArrayLength(g_GstatsState.persist_callbacks) - 1;
        if (cb_idx >= 0) {
            encoded_tpl = g_GstatsAbortMsgXor;
            do {
                decoded_msg = encoded_tpl;
                g_GstatsXorKeyPtr = g_GstatsProjectAphexKey;
                Gstats_XorBuffer(&decoded_msg, GSTATS_ABORT_MSG_LEN);
                Gstats_CompletePersistCb(cb_idx, 0, 0, &decoded_msg, 0);
                cb_idx--;
            } while (cb_idx >= 0);
        }
        Gs_ArrayFree(g_GstatsState.persist_callbacks);
        g_GstatsState.persist_callbacks = 0;
    }
}
