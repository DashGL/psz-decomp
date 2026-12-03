// FUN_0202b88c - readable. matched: src/arm9/FUN_0202b88c.c
/* Expire aged SSL session cache slots and abort SSL handshakes that exceed the timeout. */
#include "psz_nns_arm_v4.h"

void CPSi_SslTickTimeouts(s32 cur_tick)
{
    OSIntrMode irq_state = OS_DisableInterrupts();
    s32 slot_idx;
    CpsSslSessionEntry4 *entry = g_CpsSslSessionCache4;
    CpsOsThread4 *thread;

    for (slot_idx = 0; slot_idx < CPS_SSL_SESSION_SLOTS; slot_idx++, entry++) {
        if (entry->valid) {
            if (cur_tick - NNS4_S32(entry->last_used_tick) > CPS_SSL_SESSION_TIMEOUT_TICKS)
                entry->valid = 0;
        }
    }
    OS_RestoreInterrupts(irq_state);
    for (thread = g_OsThreadInfo4.list; thread; thread = thread->next) {
        CpsSoc4 *soc = thread->cps_soc;

        if (soc && soc->owner_thread && soc->is_ssl) {
            if (soc->state == CPS_TCP_STATE_ESTABLISHED_V4 &&
                soc->ssl_ctx->ssl_state < CPS_SSL_STATE_ACTIVE_V4 &&
                cur_tick - NNS4_S32(soc->timer_tick) > CPS_SSL_HS_TIMEOUT_TICKS &&
                soc->block_type == CPS_BLOCK_TCP_READ_V4) {
                soc->state = CPS_TCP_STATE_CLOSED_V4;
                soc->block_type = CPS_BLOCK_NONE_V4;
                OS_WakeupThreadDirect4(soc->owner_thread);
            }
        }
    }
}
