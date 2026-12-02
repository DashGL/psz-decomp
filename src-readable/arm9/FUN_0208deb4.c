// FUN_0208deb4 - readable. matched: src/arm9/FUN_0208deb4.c
/* Install the shared network helper vtable pointer into a host object (variant B). */
#include <psz_net.h>

extern s32 g_NetObjVtable[];

void NetObj_SetVtableB(NetObjVtableHost *host)
{
    host->vtable = g_NetObjVtable;
}
