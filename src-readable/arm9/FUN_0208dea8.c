// FUN_0208dea8 - readable. matched: src/arm9/FUN_0208dea8.c
/* Install the shared network helper vtable pointer into a host object (variant A). */
#include <psz_net.h>

extern s32 g_NetObjVtable[];

void NetObj_SetVtableA(NetObjVtableHost *host)
{
    host->vtable = g_NetObjVtable;
}
