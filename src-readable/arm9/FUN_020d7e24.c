// FUN_020d7e24 - readable. matched: src/arm9/FUN_020d7e24.c
/* Parse a server query response, updating flags and ping and notifying the callback on "\final\". */
#include "psz_upper_v8.h"

void Sb_ParseQueryResponse(SbQueryEngine *qe, SbServer *server, char *response)
{
    s32 has_final = Upper8_StrStr(response, g_SbFinalTag) != 0;
    Sb_ServerParseKeyVals(server, response);
    if (has_final) {
        u8 prev_flags = server->flags;
        server->flags = ((prev_flags & SB_FLAG_HAS_FULL_RULES) ? SB_FLAG_FINAL_FULL : SB_FLAG_FINAL_BASIC) | prev_flags;
        server->flags &= SB_FLAG_CLEAR_QUERYING;
        server->query_start_or_ping = Gs_CurrentTime() - server->query_start_or_ping;
        Sb_QueryQueueRemove(&qe->active_list, server);
        qe->list_callback(qe, 0, server, qe->instance);
    }
}
