// FUN_020d3dd8 - readable. matched: src/arm9/FUN_020d3dd8.c
/* Delete a buffered incoming GT2 message and compact subsequent message offsets. */
#include "psz_upper_v8.h"

void Gti2_RemoveIncomingMessage(Gti2Connection *conn, Gti2IncomingMsg *target, s32 target_idx)
{
    s32 start_off = target->start;
    s32 msg_len = target->len;
    s32 idx;
    s32 high_water = 0;
    s32 count;
    Gs_ArrayDeleteAt(conn->incoming_messages, target_idx);
    count = Gs_ArrayLength(conn->incoming_messages);
    for (idx = high_water; idx < count; idx++) {
        Gti2IncomingMsg *entry = Gs_ArrayNth(conn->incoming_messages, idx);
        if (entry->start > start_off) {
            s32 shifted = entry->start - msg_len;
            s32 tail_end;
            entry->start = shifted;
            tail_end = shifted + entry->len;
            if (high_water <= tail_end)
                high_water = tail_end;
        }
    }
    Gti2_BufferShorten(&conn->incoming_buffer, start_off, msg_len);
}
