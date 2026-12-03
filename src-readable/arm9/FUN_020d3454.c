// FUN_020d3454 - readable. matched: src/arm9/FUN_020d3454.c
/* Release all buffers, message arrays, filter lists, and memory owned by a GT2 connection. */
#include "psz_upper_v8.h"

void Gti2_FreeConnectionNow(Gti2Connection *conn)
{
    if (conn->initial_data)
        Gs_Free(conn->initial_data);
    if (conn->incoming_buffer.buffer)
        Gs_Free(conn->incoming_buffer.buffer);
    if (conn->outgoing_buffer.buffer)
        Gs_Free(conn->outgoing_buffer.buffer);
    if (conn->incoming_messages)
        Gs_ArrayFree(conn->incoming_messages);
    if (conn->outgoing_messages)
        Gs_ArrayFree(conn->outgoing_messages);
    if (conn->send_filters)
        Gs_ArrayFree(conn->send_filters);
    if (conn->recv_filters)
        Gs_ArrayFree(conn->recv_filters);
    Gs_Free(conn);
}
