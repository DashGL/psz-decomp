// FUN_020eb838 - readable. matched: src/arm9/FUN_020eb838.c
/* Static initializer: construct the static shop state array and register its destructor. */
#include "psz_upper_v4.h"

void *StaticInit_ShopStateAtExit(void)
{
    Upper4_ShopStateArray_Ctor(g_StaticShopStateObj);
    return Upper4_RegisterAtExit(g_StaticShopStateObj, Upper4_ShopStateArray_Dtor, g_StaticShopStateAtExitNode);
}
