// FUN_02068cd4 - readable. matched: src/arm9/FUN_02068cd4.c
/* PXI callback for ARM7 RTC responses: decodes BCD date/time/alarm packets
 * and advances two-step status2 register writes before firing the user callback.
 */
#include "psz_arm9_final_b.h"

void RTCi_PxiCallback(int tag, u32 data, int err) {
    s32 rtc_status;
    u32 command, pxi_status;
    FbRtcCallbackFn cb;

    if (err) {
        if (g_FbRtcWork.index)
            g_FbRtcWork.index = 0;
        if (g_FbRtcWork.lock)
            g_FbRtcWork.lock = 0;
        if (g_FbRtcWork.callback) {
            cb = g_FbRtcWork.callback;
            g_FbRtcWork.callback = 0;
            cb(6, g_FbRtcWork.callback_arg);
        }
        return;
    }

    command = FB_U8((data & 0x7f00) >> 8);
    pxi_status = FB_U8(data & 0xff);

    if (command == 0x30) {
        if (g_FbRtcWork.interrupt)
            g_FbRtcWork.interrupt();
        return;
    }

    if (!pxi_status) {
        rtc_status = 0;
        switch (g_FbRtcWork.sequence) {
        case 0: {
            FbRtcDate *dst = FB_AS_RTC_DATE(g_FbRtcWork.buffer[0]);
            dst->year = FbRtc_BcdToBin(FB_RTC_RAW->a.date.year);
            dst->month = FbRtc_BcdToBin(FB_RTC_RAW->a.date.month);
            dst->day = FbRtc_BcdToBin(FB_RTC_RAW->a.date.day);
            dst->week = FbRtc_CalcDayOfWeek(dst);
            break;
        }
        case 1: {
            FbRtcTime *dst = FB_AS_RTC_TIME(g_FbRtcWork.buffer[0]);
            dst->hour = FbRtc_BcdToBin(FB_RTC_RAW->a.time.hour);
            dst->minute = FbRtc_BcdToBin(FB_RTC_RAW->a.time.minute);
            dst->second = FbRtc_BcdToBin(FB_RTC_RAW->a.time.second);
            break;
        }
        case 2: {
            FbRtcDate *date_dst = FB_AS_RTC_DATE(g_FbRtcWork.buffer[0]);
            FbRtcTime *time_dst;
            date_dst->year = FbRtc_BcdToBin(FB_RTC_RAW_DATE_YEAR_BYTE());
            date_dst->month = FbRtc_BcdToBin(FB_RTC_RAW->a.date.month);
            date_dst->day = FbRtc_BcdToBin(FB_RTC_RAW->a.date.day);
            date_dst->week = FbRtc_CalcDayOfWeek(date_dst);
            time_dst = FB_AS_RTC_TIME(g_FbRtcWork.buffer[1]);
            time_dst->hour = FbRtc_BcdToBin(FB_RTC_RAW->a.time.hour);
            time_dst->minute = FbRtc_BcdToBin(FB_RTC_RAW->a.time.minute);
            time_dst->second = FbRtc_BcdToBin(FB_RTC_RAW->a.time.second);
            break;
        }
        case 6: {
            u32 *dst = FB_U32_PTR(g_FbRtcWork.buffer[0]);
            switch (FB_RTC_RAW->b.status2.int1_mode) {
            case 4:
                *dst = 1;
                break;
            default:
                *dst = 0;
                break;
            }
            break;
        }
        case 7: {
            u32 *dst = FB_U32_PTR(g_FbRtcWork.buffer[0]);
            if (FB_RTC_RAW->b.status2.int2_mode)
                *dst = 1;
            else
                *dst = 0;
            break;
        }
        case 8: {
            FbRtcAlarmParam *dst = FB_AS_RTC_ALARM(g_FbRtcWork.buffer[0]);
            dst->week = FB_RTC_RAW->b.alarm.week;
            dst->hour = FbRtc_BcdToBin(FB_RTC_RAW->b.alarm.hour);
            dst->minute = FbRtc_BcdToBin(FB_RTC_RAW->b.alarm.minute);
            dst->enable = 0;
            if (FB_RTC_RAW->b.alarm.we)
                dst->enable += 1;
            if (FB_RTC_RAW->b.alarm.he)
                dst->enable += 2;
            if (FB_RTC_RAW->b.alarm.me)
                dst->enable += 4;
            break;
        }
        case 9:
            if (!g_FbRtcWork.index) {
                if (*FB_U32_PTR(g_FbRtcWork.buffer[0]) == 1) {
                    if (FB_RTC_RAW->b.status2.int1_mode != 4) {
                        g_FbRtcWork.index++;
                        FB_RTC_RAW->b.status2.int1_mode = 4;
                        if (!FbRtc_WriteStatus2Async()) {
                            g_FbRtcWork.index = 0;
                            rtc_status = 3;
                        }
                    }
                } else if (FB_RTC_RAW->b.status2.int1_mode) {
                    g_FbRtcWork.index++;
                    FB_RTC_RAW->b.status2.int1_mode = 0;
                    if (!FbRtc_WriteStatus2Async()) {
                        g_FbRtcWork.index = 0;
                        rtc_status = 3;
                    }
                }
            } else
                g_FbRtcWork.index = 0;
            break;
        case 10:
            if (!g_FbRtcWork.index) {
                if (*FB_U32_PTR(g_FbRtcWork.buffer[0]) == 1) {
                    if (!FB_RTC_RAW->b.status2.int2_mode) {
                        g_FbRtcWork.index++;
                        FB_RTC_RAW->b.status2.int2_mode = 1;
                        if (!FbRtc_WriteStatus2Async()) {
                            g_FbRtcWork.index = 0;
                            rtc_status = 3;
                        }
                    }
                } else if (FB_RTC_RAW->b.status2.int2_mode) {
                    g_FbRtcWork.index++;
                    FB_RTC_RAW->b.status2.int2_mode = 0;
                    if (!FbRtc_WriteStatus2Async()) {
                        g_FbRtcWork.index = 0;
                        rtc_status = 3;
                    }
                }
            } else
                g_FbRtcWork.index = 0;
            break;
        case 3:
        case 4:
        case 5:
        case 11:
        case 12:
        case 13:
        case 14:
        case 15:
            break;
        default:
            g_FbRtcWork.index = 0;
            rtc_status = 4;
            break;
        }
    } else {
        g_FbRtcWork.index = 0;
        switch (pxi_status) {
        case 1:
            rtc_status = 4;
            break;
        case 2:
            rtc_status = 5;
            break;
        case 3:
            rtc_status = 1;
            break;
        case 4:
        default:
            rtc_status = 6;
            break;
        }
    }

    if (g_FbRtcWork.index)
        return;
    if (g_FbRtcWork.lock)
        g_FbRtcWork.lock = 0;
    if (g_FbRtcWork.callback) {
        cb = g_FbRtcWork.callback;
        g_FbRtcWork.callback = 0;
        cb(rtc_status, g_FbRtcWork.callback_arg);
    }
}
