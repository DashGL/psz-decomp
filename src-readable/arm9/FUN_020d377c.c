// FUN_020d377c - readable. matched: src/arm9/FUN_020d377c.c
/* Assert a non-null GT2 connection and return its stored application user-data word. */
#include "psz_upper_v3.h"

u32 Gt2_GetConnectionDataChecked(Gti2Connection *conn)
{
    if (!conn)
        Upper_AssertFail(g_Gt2ConnAssertExpr, g_Gt2MainFileName, g_Gt2GetDataFuncName, GTI2_GET_DATA_ASSERT_LINE);
    return conn->user_data;
}
