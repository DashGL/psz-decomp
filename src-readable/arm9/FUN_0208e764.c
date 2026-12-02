// FUN_0208e764 - readable. matched: src/arm9/FUN_0208e764.c
/* Free a StageDoor helper object via the core allocator and return its address. */
#include <psz_net.h>

void *StageDoor_FreeSelf(void *obj)
{
    psz_delete(obj);
    return obj;
}
