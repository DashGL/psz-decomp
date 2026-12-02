// FUN_0209657c - readable. matched: src/arm9/FUN_0209657c.c
/* Zero a FieldChatEntry header and run its embedded sub-initializer. */
#include <psz_world_fx.h>

FieldChatEntry *FieldChatEntry_Init(FieldChatEntry *entry)
{
    crt_clear(entry->raw_bytes, FIELD_CHAT_ENTRY_CLEAR_BYTES);
    entry->flag_a = 0;
    entry->flag_b = 0;
    FieldChatEntry_InitSub(entry);
    return entry;
}
