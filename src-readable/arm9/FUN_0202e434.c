// FUN_0202e434 - readable. matched: src/arm9/FUN_0202e434.c
/* Initialize WCM DMA channel, 4-byte-aligned AP list pool buffer, mode, and callback. */
#include "psz_nns_arm_v4.h"

void WCMi_InitConfig(const WcmConfig4 *cfg, s32 notify_cb)
{
    if (!cfg) {
        g_WcmWork4->dmano = 3;
        g_WcmWork4->ap_list_pool = 0;
        g_WcmWork4->ap_list_buf_size = 0;
        g_WcmWork4->ap_list_mode = 0;
    } else {
        g_WcmWork4->dmano = cfg->dmano & 3;
        if (NNS4_ALIGN_PAD_4(cfg->pbdbuffer) + WCM_AP_LIST_MIN_BUF > cfg->nbdbuffer) {
            g_WcmWork4->ap_list_pool = 0;
            g_WcmWork4->ap_list_buf_size = 0;
        } else {
            g_WcmWork4->ap_list_pool = NNS4_PTR(NNS4_ALIGN_UP_4(cfg->pbdbuffer));
            g_WcmWork4->ap_list_buf_size = cfg->nbdbuffer - NNS4_ALIGN_PAD_4(cfg->pbdbuffer);
            MI_CpuFill8(g_WcmWork4->ap_list_pool, 0, g_WcmWork4->ap_list_buf_size);
        }
        g_WcmWork4->ap_list_mode = cfg->nbdmode;
    }
    g_WcmWork4->notify_cb = notify_cb;
}
