// FUN_020cccd4 - readable. matched: src/arm9/FUN_020cccd4.c
/* Unpack a 32-bit GP packed date integer into day, month, and year and validate the date. */
#include "psz_upper_v7.h"

s32 Gpi_IntToDate(GpiConnection **conn_ptr, s32 packed_date, s32 *out_day, s32 *out_month, s32 *out_year)
{
    s32 day_val = UPPER7_TO_U8(packed_date >> 24);
    s32 month_val = UPPER7_TO_U8(packed_date >> 16);
    s32 year_val = UPPER7_TO_U16(packed_date);
    if (!Gpi_IsValidDate(day_val, month_val, year_val))
        Upper7_AssertFailed(g_GpiValidDateExpr, g_GpiInfoFileName, g_GpiIntToDateFuncName, GPI_ASSERT_INT_TO_DATE_LINE);
    if (!Gpi_IsValidDate(day_val, month_val, year_val)) {
        Gpi_SetErrorString(conn_ptr, g_GpiErrInvalidDate);
        return GP_ERR_PARAM;
    }
    *out_day = day_val;
    *out_month = month_val;
    *out_year = year_val;
    return GP_ERR_OK;
}
