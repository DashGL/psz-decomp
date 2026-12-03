// FUN_020d7ce8 - readable. matched: src/arm9/FUN_020d7ce8.c
/* Parse a QR2 server-browser query response (challenge, basic fields, split or full rules) and notify the list callback. */
#include "psz_arm9_final_d.h"

void FdSb_ParseQueryResponse(FdSbQueryEngine *qe, FdSbServer *server, const char *buf, int len)
{
    if (*buf && *buf != 9)
        return;
    len -= 5;
    buf += 5;
    if (server->flags & 0x80) {
        server->flags &= 0x7f;
        if (len > 0) {
            server->challenge = FdCrt_Atoi(buf);
            FdSb_ListRemove(qe->query_list, server);
            FdSb_SendServerQuery(qe, server);
            qe->list_cb(qe, 3, server, qe->cb_instance);
            return;
        }
    } else if (server->flags & 4) {
        int idx;
        for (idx = 0; idx < qe->num_basic_fields; idx++) {
            int str_len = FdSb_NextNullStrLen(buf, len);
            if (str_len < 0)
                break;
            if (!FdSb_IsKeyHidden(FdSb_KeyNameTableDat[qe->basic_fields[idx]]))
                FdSb_ServerAddKeyVal(server, FdSb_KeyNameTableDat[qe->basic_fields[idx]], buf);
            buf += str_len;
            len -= str_len;
        }
        server->flags |= 0x41;
    } else {
        if (*buf && !crt_memcmp(FdSb_SplitHeaderDat, buf, 8)) {
            FdSb_ServerParseSplitKeys(server, buf, len);
            if (server->split_state != 0xff)
                return;
            server->flags |= 0x43;
        } else {
            FdSb_ServerParseFullKeys(server, buf, len);
            server->flags |= 0x43;
        }
    }
    server->flags &= 0xf3;
    server->update_time = FdGs_CurrentTime() - server->update_time;
    FdSb_ListRemove(qe->query_list, server);
    qe->list_cb(qe, 0, server, qe->cb_instance);
}
