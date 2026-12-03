// FUN_02028804 - readable. matched: src/arm9/FUN_02028804.c
/* Search the 4-slot SSL session cache by session_id and restore master_secret on a hit. */
#include "psz_nns_arm_v3.h"

void CPSi_SslLookupSessionCache(CpsSslConnection *ssl)
{
    s32 slot_idx;
    OSIntrMode irq = OS_DisableInterrupts();
    CpsSslSessionEntry *slot = g_CpsSslSessionCache;

    slot_idx = 0;
    ssl->session_resumed = 0;
    for (; slot_idx < CPS_SSL_SESSION_CACHE_SLOTS; slot_idx++, slot++) {
        if (slot->valid && !slot->remote_ip && !slot->remote_port &&
            !CRT_MemCmp(slot->session_id, ssl->session_id, CPS_SSL_SESSION_ID_LEN)) {
            MI_CpuCopy8(slot->master_secret, ssl->master_secret, CPS_SSL_MASTER_SECRET_LEN);
            ssl->session_resumed = 1;
            break;
        }
    }
    OS_RestoreInterrupts(irq);
}
