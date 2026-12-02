// FUN_020bf048 - readable. matched: src/arm9/FUN_020bf048.c
/* Unlink a collision slot from its doubly-linked group list and clear its links. */
#include <psz_engine_v4.h>

void Col2DSlot_UnlinkFromList(void *unused_mgr, Col2DSlot *entry)
{
    entry->prev->next = entry->next;
    if (entry->next)
        entry->next->prev = entry->prev;
    entry->next = 0;
    entry->prev = 0;
}
