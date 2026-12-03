// FUN_020274c0 - readable. matched: src/arm9/FUN_020274c0.c
/* Round a SOCL send chunk size down to a multiple of twice the effective TCP segment unit. */
#include "psz_nns_arm_v4.h"

s32 SOCLi_AlignSendChunkSize(s32 max_bytes)
{
    CpsSoc4 *cur_soc = g_OsThreadInfo4.current->cps_soc;
    OSIntrMode irq_state = OS_DisableInterrupts();
    s32 step_bytes;

    if (cur_soc) {
        s32 seg_size = cur_soc->peer_mss;
        s32 peer_win;

        if (seg_size && (peer_win = cur_soc->peer_window)) {
            s32 cfg_mss = g_SoclCpsInitCfg.mss;

            if (seg_size > peer_win)
                seg_size = peer_win;
            if (seg_size > cfg_mss)
                seg_size = cfg_mss;
            step_bytes = seg_size << 1;
        } else
            step_bytes = g_SoclCpsInitCfg.mss << 1;
    } else
        step_bytes = g_SoclCpsInitCfg.mss << 1;
    OS_RestoreInterrupts(irq_state);
    if (step_bytes > 0) {
        s32 chunks = max_bytes / step_bytes;

        if (chunks > 0)
            return step_bytes * chunks;
    }
    return max_bytes;
}
