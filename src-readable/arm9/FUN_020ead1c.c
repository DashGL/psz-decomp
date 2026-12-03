// FUN_020ead1c - readable. matched: src/arm9/FUN_020ead1c.c
/* Regenerate a distinct DWC pseudo-ID and check digit using RTC time and MAC address. */
#include "psz_arm9_final_d.h"

int FdDwcAuth_RegeneratePseudoId(FdDwcIdentity *self)
{
    u8 mac[6] = {0, 0, 0, 0, 0, 0};
    FdDwcRtcDate date;
    FdDwcRtcTime time;

    FdDwcAuth_ClearSeed(self);
    FdRtc_Init();
    if (FdRtc_GetDate(&date))
        return 0;
    if (FdRtc_GetTime(&time))
        return 0;
    {
        s64 rtc_sec = FdRtc_DateTimeToSeconds(&date, &time);
        u32 seed;
        if (rtc_sec < 0)
            return 0;
        seed = rtc_sec;
        if (FdOs_IsTickAvailable())
            seed += FD_FN_ADDR_U32(FdOs_GetTick);
        FdOs_GetMacAddress(mac);
        {
            u8 non_nintendo = ((FD_AS_U32(mac[0]) << 16) | (FD_AS_U32(mac[1]) << 8) | mac[2]) != FD_MAC_OUI_NINTENDO;
            u32 mac_lo = (FD_AS_U32(mac[3]) << 16) | (FD_AS_U32(mac[4]) << 8) | mac[5];
            seed = FD_LCG_STEP(seed);
            self->sub_id = ((seed >> 16) * 1000) >> 16;
            self->backup_id = 0;
            while (!self->backup_id) {
                seed = FD_LCG_STEP(seed);
                while (!seed || self->random_key == FD_AS_U16(seed))
                    seed = FD_LCG_STEP(seed);
                self->random_key = seed;
                self->backup_id = FdDwcAuth_BuildPseudoId(self->random_key, mac_lo, non_nintendo, 0);
            }
        }
    }
    return 1;
}
