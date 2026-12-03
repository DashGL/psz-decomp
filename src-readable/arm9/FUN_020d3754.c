// FUN_020d3754 - readable. matched: src/arm9/FUN_020d3754.c
/* Assert a non-null GT2 connection and store its application user-data word. */
#include "psz_upper_v3.h"

void Gt2_SetConnectionDataChecked(Gti2Connection *conn, u32 user_data)
{
    if (!conn)
        Upper_AssertFail(g_Gt2ConnAssertExpr, g_Gt2MainFileName, g_Gt2SetDataFuncName, GTI2_SET_DATA_ASSERT_LINE);
    conn->user_data = user_data;
}
