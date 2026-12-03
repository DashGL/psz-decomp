// FUN_020643d4 - readable. matched: src/arm9/FUN_020643d4.c
/* Dispatch a Multiboot MP transmit request in parent or child mode and translate WM_ERRCODE_OPERATING. */
#include "psz_nitro_arm_v5.h"

static inline u32 MBi_FinishMpSend(u32 result)
{
    if (result == WM_ERRCODE_OPERATING)
        g_MbWirelessGlobal.work->is_sending = 1;
    return result == WM_ERRCODE_OPERATING ? WM_ERRCODE_SUCCESS : result;
}

u32 MBi_SendMPData(u32 data, u32 length, u32 dest_bmp)
{
    MBWirelessWork *wl_work = g_MbWirelessGlobal.work;
    u16 send_len = N5_U16(length);
    u16 dest_mask = N5_U16(dest_bmp);
    if (!wl_work->mp_ready || wl_work->is_ending == 1)
        return 1;
    switch (wl_work->mode) {
    case 1: {
        u16 poll_delay = !wl_work->cont_send ? 1000 : 0;
        return MBi_FinishMpSend(MBi_SetMpDataRaw(wl_work->parent_mp_callback, data, send_len, poll_delay, dest_mask));
    }
    case 2:
        return MBi_FinishMpSend(MBi_SetMpDataRaw(N5_U32(MBi_ChildMpCallback), data, send_len, 0, dest_mask));
    default:
        return 1;
    }
}
