// FUN_0208ed3c - readable. matched: src/arm9/FUN_0208ed3c.c
/* Free a StageTrigger helper object via the core allocator and return its address. */
#include <psz_net.h>

void *StageTrigger_FreeSelf(void *obj)
{
    psz_delete(obj);
    return obj;
}
