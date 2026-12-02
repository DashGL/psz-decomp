// FUN_0208dec4 - readable. matched: src/arm9/FUN_0208dec4.c
/* Free a network helper object via the core allocator and return its address. */
#include <psz_net.h>

void *NetObj_FreeSelf(void *obj)
{
    psz_delete(obj);
    return obj;
}
