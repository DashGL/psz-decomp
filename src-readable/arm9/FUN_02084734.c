// FUN_02084734 - readable. matched: src/arm9/FUN_02084734.c
/* Lazily resolve a loaded .rel resource buffer into its table pointer and cache it. */
#include <psz_item.h>

void *RelResource_GetTable(RelResourceSlot *slot)
{
    if (!slot->table && slot->raw_buf && slot->raw_buf[0])
        slot->table = Rel_ResolveTable(slot->raw_buf);
    return slot->table;
}
