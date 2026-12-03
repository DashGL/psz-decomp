// FUN_02028898 - readable. matched: src/arm9/FUN_02028898.c
/* Look up a cached SSL session by remote IP/port and restore its ID and master secret. */
#include "psz_nns_arm_v4.h"

void CPSi_SslFindSessionCache(CpsSslConnection4 *ssl, s32 remote_ip, u16 remote_port)
{
    OSIntrMode irq_state = OS_DisableInterrupts();
    s32 slot_idx = 0;
    CpsSslSessionEntry4 *entry = g_CpsSslSessionCache4;

    ssl->session_id_valid = 0;
    for (; slot_idx < CPS_SSL_SESSION_SLOTS; slot_idx++, entry++) {
        if (entry->valid && entry->remote_ip == remote_ip && entry->remote_port == remote_port) {
            MI_CpuCopy8(entry->session_id, ssl->session_id, CPS_SSL_SESSION_ID_BYTES);
            MI_CpuCopy8(entry->master_secret, ssl->master_secret, CPS_SSL_MASTER_SECRET_BYTES);
            entry->last_used_tick = NNS4_TICK_TO_CPS(OS_GetTick4());
            ssl->session_id_valid = 1;
            break;
        }
    }
    OS_RestoreInterrupts(irq_state);
}
