// FUN_020eab5c - readable. matched: src/arm9/FUN_020eab5c.c
/* Generate a new DWC pseudo-ID and check digit from RTC time and MAC address entropy. */
#include "psz_arm9_final_d.h"

int FdDwcAuth_GeneratePseudoId(FdDwcAuthIdSeed *out)
{
    FdDwcRtcDate date;
    FdDwcRtcTime time;
    u8 mac[8], non_nintendo;
    s64 rtc_sec;
    u32 seed, mac_lo;

    FdDwcAuth_ClearSeed(out);
    FdRtc_Init();
    if (FdRtc_GetDate(&date))
        return 0;
    if (FdRtc_GetTime(&time))
        return 0;
    rtc_sec = FdRtc_DateTimeToSeconds(&date, &time);
    seed = rtc_sec;
    if (rtc_sec < 0)
        return 0;
    if (FdOs_IsTickAvailable())
        seed += FD_FN_ADDR_U32(FdOs_GetTick);
    FdOs_GetMacAddress(mac);
    non_nintendo = ((mac[0] << 16) | (mac[1] << 8) | mac[2]) != FD_MAC_OUI_NINTENDO;
    mac_lo = (mac[3] << 16) | (mac[4] << 8) | mac[5];
    seed = FD_LCG_STEP(seed);
    out->check_digit = ((seed >> 16) * 1000u) >> 16;
    out->auth_id = 0;
    if (!out->random_key) {
        out->pseudo_id = 0;
        if (!out->pseudo_id) {
            do {
                seed = FD_LCG_STEP(seed);
                while (!seed)
                    seed = FD_LCG_STEP(seed);
                out->random_key = seed;
                out->pseudo_id = FdDwcAuth_BuildPseudoId(out->random_key, mac_lo, non_nintendo, 0);
            } while (!out->pseudo_id);
        }
    } else {
        out->pseudo_id = 0;
        if (!out->pseudo_id) {
            do {
                out->random_key++;
                out->pseudo_id = FdDwcAuth_BuildPseudoId(out->random_key, mac_lo, non_nintendo, 0);
            } while (!out->pseudo_id);
        }
    }
    return 1;
}
