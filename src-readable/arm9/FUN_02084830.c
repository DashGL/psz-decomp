// FUN_02084830 - readable. matched: src/arm9/FUN_02084830.c
/* Extract an entry from a ZARC archive into a 16-byte-aligned RelResourceSlot buffer. */
#include <psz_item.h>

void RelResource_LoadFromZarc(RelResourceSlot *slot, void *zarc, u32 entry_id)
{
    RelResource_Release(slot);
    if (zarc) {
        int size = ZARC_GetEntrySize(zarc, entry_id);
        if (size > 0) {
            u8 *buf = psz_new_aligned(size, 16);
            slot->raw_buf = buf;
            if (buf) {
                buf[0] = 0;
                ZARC_ExtractEntry(zarc, entry_id, slot->raw_buf, 0);
            }
        }
    }
}
