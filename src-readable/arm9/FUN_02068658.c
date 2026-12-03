// FUN_02068658 - readable. matched: src/arm9/FUN_02068658.c
/* Collect 32 bytes of low-entropy hardware state (VCOUNT, tick, MAC, GXSTAT, RTC, keys) for PRNG seeding. */
#include "psz_arm_tail_v1.h"

void AT1_OS_GetLowEntropyData(u32 *out_buf)
{
    const At1OsSystemWork *sys = OS_SYSTEM_WORK_PTR;
    const u8 *mac = sys->mac_address;
    u16 vcount = AT1_REG_VCOUNT;

    out_buf[0] = (AT1_U32(vcount) << 16) | OSi_GetTickLo();
    out_buf[1] = (AT1_U32(*AT1_CU16_PTR(mac + 4)) << 16) ^ AT1_U32(g_OsTickCounter);
    out_buf[2] = sys->rtc_offset ^ (AT1_U32(g_OsTickCounter >> 32) ^ *AT1_CU32_PTR(mac));
    out_buf[2] ^= AT1_REG_GXSTAT;
    out_buf[3] = sys->boot_checksum_a;
    out_buf[4] = sys->boot_checksum_b;
    out_buf[5] = (AT1_U32(sys->rtc_time_word) << 16) ^ sys->rtc_date_word;
    out_buf[6] = (AT1_U32(sys->mic_raw_a) << 16) | sys->mic_raw_b;
    out_buf[7] = (AT1_REG_KEYINPUT | AT1_REG_KEYXY) | (AT1_U32(sys->touch_status) << 16);
}
