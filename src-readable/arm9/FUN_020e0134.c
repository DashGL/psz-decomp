// FUN_020e0134 - readable. matched: src/arm9/FUN_020e0134.c
/* Parse an HTTP Date header string, compare it to the DS RTC, and store the calibrated network-time offset. */
#include "psz_arm9_final_d.h"

int FdDwcTime_SyncFromHttpDate(const char *date_str)
{
    FdDwcRtcDate rtc_date;
    FdDwcRtcTime rtc_time;
    char work_buf[0x20];
    s64 rtc_sec, http_sec;
    int month_idx;

    if (FdCrt_StrLen(date_str) == FdCrt_StrLen(FdDwcTime_SampleDateDat) &&
        date_str[7] == ' ' && date_str[11] == ' ' && date_str[16] == ' ' &&
        date_str[19] == ':' && date_str[22] == ':' && date_str[25] == ' ' &&
        !FdRtc_GetDateTime(&rtc_date.year, &rtc_time.hour)) {
        rtc_sec = FdRtc_DateTimeToSeconds(&rtc_date, &rtc_time);
        if (rtc_sec != -1LL) {
            FdCrt_StrCpy(work_buf, date_str);
            work_buf[7] = 0;
            work_buf[11] = 0;
            work_buf[16] = 0;
            work_buf[19] = 0;
            work_buf[22] = 0;
            work_buf[25] = 0;
            FdCrt_ErrnoDat = 0;
            rtc_date.year = FdCrt_Atoi(&work_buf[12]);
            if (FdCrt_ErrnoDat != 0x22) {
                rtc_date.year -= 2000;
                rtc_date.month = 13;
                for (month_idx = 0; month_idx < 12; month_idx++) {
                    if (!FdCrt_StrCmp(FdDwcTime_MonthNamesDat[month_idx], &work_buf[8])) {
                        rtc_date.month = month_idx + 1;
                        break;
                    }
                }
                if (rtc_date.month <= 12) {
                    FdCrt_ErrnoDat = 0;
                    rtc_date.day = FdCrt_Atoi(&work_buf[5]);
                    if (FdCrt_ErrnoDat != 0x22) {
                        FdCrt_ErrnoDat = 0;
                        rtc_time.hour = FdCrt_Atoi(&work_buf[17]);
                        if (FdCrt_ErrnoDat != 0x22) {
                            FdCrt_ErrnoDat = 0;
                            rtc_time.minute = FdCrt_Atoi(&work_buf[20]);
                            if (FdCrt_ErrnoDat != 0x22) {
                                FdCrt_ErrnoDat = 0;
                                rtc_time.second = FdCrt_Atoi(&work_buf[23]);
                                if (FdCrt_ErrnoDat != 0x22) {
                                    http_sec = FdRtc_DateTimeToSeconds(&rtc_date, &rtc_time);
                                    if (http_sec != -1LL) {
                                        FdDwcTime_OffsetDat.offset_sec = rtc_sec - http_sec;
                                        FdDwcTime_OffsetDat.rtc_sec = rtc_sec;
                                        FdDwcTime_OffsetDat.valid = 1;
                                        return 1;
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}
