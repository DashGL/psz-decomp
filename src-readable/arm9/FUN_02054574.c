// FUN_02054574 - readable. matched: src/arm9/FUN_02054574.c
/* Start Multi-Play mode with extended polling, retry, and continuous-send parameters. */
#include "psz_nitro_arm_v5.h"

s32 WM_StartMPEx(void *callback, void *recv_buf, u32 recv_size, void *send_buf, u16 send_size,
                 u16 mp_freq, u16 default_retry, s32 min_poll, s32 single_pkt, s32 cont_send, s32 ignore_size)
{
    WMMpStartParam mp_param;
    MI_CpuFill32(0, &mp_param, sizeof(mp_param));
    mp_param.mask = WM_MP_START_FLAGS_EX;
    mp_param.min_poll_bmp_mode = mp_freq;
    mp_param.single_packet_mode = mp_freq;
    mp_param.max_frequency = default_retry;
    mp_param.default_retry_count = N5_U8(min_poll);
    mp_param.min_poll_bmp_mode_flag = N5_U8(single_pkt);
    mp_param.ignore_size_precheck = N5_U8(ignore_size);
    if (cont_send && mp_freq) {
        mp_param.mask |= WM_MP_START_FLAG_CONT_SEND;
        mp_param.ignore_fatal_error_mode = mp_freq;
    }
    return WMi_StartMP(callback, recv_buf, recv_size, send_buf, send_size, &mp_param);
}
