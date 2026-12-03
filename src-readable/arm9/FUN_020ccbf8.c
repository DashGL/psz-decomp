// FUN_020ccbf8 - readable. matched: src/arm9/FUN_020ccbf8.c
/* Validate a GameSpy GP calendar date (day, month, year) including leap years and 1900..2079-06-06. */
#include "psz_upper_v7.h"

s32 Gpi_IsValidDate(s32 day, s32 month, s32 year)
{
    if (day == 0 && month == 0 && year == 0)
        return 1;
    if (day < 0 || month < 0 || year < 0)
        return 0;
    switch (month) {
    case 0:
        if (day)
            return 0;
        break;
    case 1:
    case 3:
    case 5:
    case 7:
    case 8:
    case 10:
    case 12:
        if (day > 31)
            return 0;
        break;
    case 4:
    case 6:
    case 9:
    case 11:
        if (day > 30)
            return 0;
        break;
    case 2:
        if ((year % 4 == 0 && year % 100) || year % 400 == 0) {
            if (day > 29)
                return 0;
        } else {
            if (day > 28)
                return 0;
        }
        break;
    default:
        return 0;
    }
    if (year < GP_DATE_MIN_YEAR)
        return 0;
    if (year > GP_DATE_MAX_YEAR)
        return 0;
    if (year == GP_DATE_MAX_YEAR) {
        if (month > GP_DATE_MAX_MONTH)
            return 0;
        if (month == GP_DATE_MAX_MONTH) {
            if (day > GP_DATE_MAX_DAY)
                return 0;
        }
    }
    return 1;
}
