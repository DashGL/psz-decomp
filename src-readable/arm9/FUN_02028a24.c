// FUN_02028a24 - readable. matched: src/arm9/FUN_02028a24.c
/* Invalidate any SSL session cache entry matching ssl->session_id under IRQ lock. */
#include "psz_nns_arm_v3.h"

void CPSi_SslInvalidateSession(CpsSslConnection *ssl)
{
    s32 slot_idx;
    OSIntrMode irq = OS_DisableInterrupts();
    CpsSslSessionEntry *slot = g_CpsSslSessionCache;

    for (slot_idx = 0; slot_idx < CPS_SSL_SESSION_CACHE_SLOTS; slot_idx++, slot++) {
        if (slot->valid && !CRT_MemCmp(slot->session_id, ssl->session_id, CPS_SSL_SESSION_ID_LEN)) {
            slot->valid = 0;
            break;
        }
    }
    OS_RestoreInterrupts(irq);
}
