// FUN_02054618 - readable. matched: src/arm9/FUN_02054618.c
/* Start Multi-Play mode with default parameter flags and the requested MP frequency. */
#include "psz_nitro_arm_v5.h"

s32 WM_StartMP(void *callback, void *recv_buf, u32 recv_size, void *send_buf, u16 send_size, u16 mp_freq)
{
    WMMpStartParam mp_param;
    MI_CpuFill32(0, &mp_param, sizeof(mp_param));
    mp_param.mask = WM_MP_START_FLAGS_DEFAULT;
    mp_param.min_poll_bmp_mode = mp_freq;
    mp_param.single_packet_mode = mp_freq;
    return WMi_StartMP(callback, recv_buf, recv_size, send_buf, send_size, &mp_param);
}
