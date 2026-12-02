// FUN_020963b0 - readable. matched: src/arm9/FUN_020963b0.c
/* Clear the 768-byte field chat slot payload and its four trailing state bytes. */
#include <psz_net_ext.h>

FieldChatSlotTable *FieldChatSlotTable_Clear(FieldChatSlotTable *table)
{
    crt_clear(table->payload, FIELD_CHAT_PAYLOAD_BYTES);
    table->flag_a = 0;
    table->flag_b = 0;
    crt_clear(table->tail, FIELD_CHAT_TAIL_BYTES);
    return table;
}
