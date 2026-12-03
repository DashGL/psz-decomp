// FUN_02069434 - readable. matched: src/arm9/FUN_02069434.c
/* Compute the day of week (0=Sunday..6=Saturday) for an RTCDate using Zeller's congruence. */
#include <psz_nitro_arm_v2.h>

s32 RTC_GetDayOfWeek(const RTCDate *date)
{
    s32 full_year = NITRO_S32(date->year + RTC_EPOCH_YEAR_BASE);
    s32 zeller_month = NITRO_S32(date->month - 2);
    s32 century;
    s32 day_of_month = NITRO_S32(date->day);

    if (zeller_month < 1) {
        full_year -= 1;
        zeller_month += 12;
    }
    century = full_year / 100;
    full_year %= 100;
    return (day_of_month + (26 * zeller_month - 2) / 10 + full_year +
            full_year / 4 + century / 4 + 5 * century) % 7;
}
