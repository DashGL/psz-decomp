// FUN_020d7c70 - readable. matched: src/arm9/FUN_020d7c70.c
/* Queue or immediately start a ServerBrowsing server query of the requested type (basic, full, or keys). */
#include "psz_upper_v9.h"

void Sb_QueryEngineUpdateServer(SbQueryEngine *qe, SbServer *server, s32 add_front, s32 query_type, s32 use_full_keys)
{
    server->state &= SB_QSTATE_KEEP_MASK;
    server->split_response_bitmap = 0;
    server->query_start_time = 0;
    if (query_type == SB_QTYPE_KEYS)
        return;
    if (query_type == SB_QTYPE_BASIC)
        server->state |= SB_QSTATE_BASIC_PENDING;
    else if (query_type == SB_QTYPE_FULL)
        server->state |= SB_QSTATE_FULL_PENDING;
    else if (query_type == SB_QTYPE_KEYS)
        server->state |= SB_QSTATE_KEYS_PENDING;
    else
        return;
    if (use_full_keys && (query_type == SB_QTYPE_BASIC || query_type == SB_QTYPE_FULL))
        server->state |= SB_QSTATE_FULL_KEYS;
    if (qe->active_count < qe->max_updates) {
        Sb_QueryEnginePushServer(qe, server, add_front);
        return;
    }
    if (add_front)
        Sb_FifoAddFront(qe->pending_queue, server);
    else
        Sb_FifoAddBack(qe->pending_queue, server);
}
