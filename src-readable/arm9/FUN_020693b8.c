// FUN_020693b8 - readable. matched: src/arm9/FUN_020693b8.c
/* Convert an RTCTime hour/minute/second triple into total seconds since midnight. */
#include <psz_nitro_arm_v2.h>

s32 RTC_ConvertTimeToSecond(const RTCTime *time)
{
    return (time->hour * 60u + time->minute) * 60u + time->second;
}
