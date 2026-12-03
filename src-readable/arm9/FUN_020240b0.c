// FUN_020240b0 - readable. matched: src/arm9/FUN_020240b0.c
/* Send up to three TCP SYN retries and sleep until the handshake establishes or IP drops. */
#include "psz_nns_arm_v4.h"

s32 CPSi_TcpConnect(CpsSoc4 *soc)
{
    u32 attempt;
    u32 init_seq = CPSi_NextRandomU324();

    for (attempt = 0; attempt < CPS_TCP_CONNECT_MAX_RETRIES; attempt++) {
        OSIntrMode irq_state;

        soc->snd_nxt = init_seq;
        soc->state = CPS_TCP_STATE_SYN_SENT_V4;
        soc->timer_tick = NNS4_TICK_TO_CPS(OS_GetTick4());
        CPSi_SendTcpControlOrArp4(soc, CPS_TCP_FLAG_SYN, CPS_TCP_CONNECT_OPT_SYN);
        irq_state = OS_DisableInterrupts();
        if (soc->state == CPS_TCP_STATE_SYN_SENT_V4 && g_CpsState4.my_ip) {
            soc->block_type = CPS_BLOCK_TCP_CONNECT_V4;
            OS_SleepThread4(0);
        }
        OS_RestoreInterrupts(irq_state);
        if (soc->state == CPS_TCP_STATE_ESTABLISHED_V4)
            return 0;
        if (!g_CpsState4.my_ip)
            break;
    }
    return 1;
}
