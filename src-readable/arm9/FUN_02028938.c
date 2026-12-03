// FUN_02028938 - readable. matched: src/arm9/FUN_02028938.c
/* Store an SSL session ID and master secret in the 4-slot cache, evicting the oldest entry if full. */
#include "psz_nns_arm_v4.h"

void CPSi_SslStoreSessionCache(CpsSslConnection4 *ssl, s32 remote_ip, u16 remote_port)
{
    s32 slot_idx;
    CpsSslSessionEntry4 *victim;
    u32 oldest_age;
    OSIntrMode irq_state = OS_DisableInterrupts();
    u32 now_tick = NNS4_TICK_TO_CPS(OS_GetTick4());

    victim = &g_CpsSslSessionCache4[0];
    oldest_age = 0;
    for (slot_idx = 0; slot_idx < CPS_SSL_SESSION_SLOTS; slot_idx++) {
        CpsSslSessionEntry4 *entry = &g_CpsSslSessionCache4[slot_idx];

        if (entry->valid && remote_ip && remote_ip == entry->remote_ip && remote_port && remote_port == entry->remote_port) {
            victim = entry;
            break;
        }
        if (oldest_age != CPS_IPV4_BROADCAST_V4) {
            if (!entry->valid) {
                oldest_age = CPS_IPV4_BROADCAST_V4;
                victim = entry;
            } else {
                u32 age = now_tick - entry->last_used_tick;

                if (age > oldest_age) {
                    oldest_age = age;
                    victim = entry;
                }
            }
        }
    }
    MI_CpuCopy8(ssl->session_id, victim->session_id, CPS_SSL_SESSION_ID_BYTES);
    MI_CpuCopy8(ssl->master_secret, victim->master_secret, CPS_SSL_MASTER_SECRET_BYTES);
    victim->last_used_tick = now_tick;
    victim->valid = 1;
    victim->remote_ip = remote_ip;
    victim->remote_port = remote_port;
    OS_RestoreInterrupts(irq_state);
}
