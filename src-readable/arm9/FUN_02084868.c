// FUN_02084868 - readable. matched: src/arm9/FUN_02084868.c
/* Release any previous resource in *slot, load a .rel file from NitroFS, and
 * resolve its table pointer via Rel_ResolveTable. */
#include <psz_item.h>

void RelResource_Load(RelResourceSlot *slot, const char *path)
{
    u32 loaded_size;

    RelResource_Release(slot);
    loaded_size = 0;
    slot->raw_buf = File_LoadAligned(path, &loaded_size, -16);
    if (slot->raw_buf)
        slot->table = Rel_ResolveTable(slot->raw_buf);
}
