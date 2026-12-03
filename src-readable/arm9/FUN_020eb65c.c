// FUN_020eb65c - readable. matched: src/arm9/FUN_020eb65c.c
/* Static initializer: construct static net object slot B and register its destructor. */
#include "psz_upper_v4.h"

void *StaticInit_NetObjSlotB(void)
{
    Upper4_NetObj_Ctor(g_StaticNetObjSlotB);
    return Upper4_RegisterAtExit(g_StaticNetObjSlotB, Upper4_NetObj_Dtor, g_StaticNetObjAtExitNodeB);
}
