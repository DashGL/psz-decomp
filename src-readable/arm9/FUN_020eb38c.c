// FUN_020eb38c - readable. matched: src/arm9/FUN_020eb38c.c
/* Run ARM9 C++ static constructors for the game's descriptor tables and global object instances. */
#include "psz_upper_v9.h"

u32 Psz_StaticInitTables(void)
{
    Upper9_StaticSmallCtor(g_StaticInitObjA);
    Upper9_StaticLargeCtor(g_StaticInitObjB);
    Upper9_ConstructArray(g_StaticInitTableSmall, PSZ_STATIC_ARRAY_COUNT, PSZ_STATIC_SMALL_STRIDE,
                          UPPER9_FN_TO_VOID(Upper9_StaticSmallCtor), 0);
    Upper9_ConstructArray(g_StaticInitTableLarge, PSZ_STATIC_ARRAY_COUNT, PSZ_STATIC_LARGE_STRIDE,
                          UPPER9_FN_TO_VOID(Upper9_StaticLargeCtor), 0);
    Upper9_StaticSmallCtor(g_StaticInitObjC);
    Upper9_StaticLargeCtor(g_StaticInitObjF);
    Upper9_StaticSmallCtor(g_StaticInitObjD);
    Upper9_StaticLargeCtor(g_StaticInitObjG);
    Upper9_StaticSmallCtor(g_StaticInitObjE);
    return Upper9_StaticLargeCtor(g_StaticInitObjH);
}
