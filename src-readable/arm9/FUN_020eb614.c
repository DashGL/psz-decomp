// FUN_020eb614 - readable. matched: src/arm9/FUN_020eb614.c
/* Static initializer: construct static net object slot A and register its destructor. */
#include "psz_upper_v4.h"

void *StaticInit_NetObjSlotA(void)
{
    Upper4_NetObj_Ctor(g_StaticNetObjSlotA);
    return Upper4_RegisterAtExit(g_StaticNetObjSlotA, Upper4_NetObj_Dtor, g_StaticNetObjAtExitNodeA);
}
