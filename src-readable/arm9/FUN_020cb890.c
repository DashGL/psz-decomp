// FUN_020cb890 - readable. matched: src/arm9/FUN_020cb890.c
/* Invoke a queued GameSpy GP callback node and release all type-specific heap buffers owned by its payload. */
#include "psz_game_v10.h"

void GpCallback_InvokeAndFree(G10GpConn *conn, G10GpCbNode *node)
{
    if (!node->notify)
        G10_AssertFail(G10_GpAssertCbFn, G10_GpAssertCbMsg, G10_GpAssertCbFile, 110);
    if (!node->payload)
        G10_AssertFail(G10_GpAssertCbPayload, G10_GpAssertCbMsg, G10_GpAssertCbFile, 111);
    node->notify(conn, node->payload, node->user_data);
    if (node->type == 2) {
        G10_GsFree(G10_GP_PAYLOAD_PTR(node->payload, 8));
        G10_GP_PAYLOAD_PTR(node->payload, 8) = 0;
    } else if (node->type == 11) {
        G10_GsFree(G10_GP_PAYLOAD_PTR(node->payload, 8));
        G10_GP_PAYLOAD_PTR(node->payload, 8) = 0;
    } else if (node->type == 3) {
        char *data = node->payload;
        int idx;
        for (idx = 0; idx < G10_GP_PAYLOAD_INT(data, 0x38); ++idx) {
            G10_GsFree(G10_GP_PAYLOAD_ARR(data, 0x3c)[idx]);
            G10_GP_PAYLOAD_ARR(data, 0x3c)[idx] = 0;
            G10_GsFree(G10_GP_PAYLOAD_ARR(data, 0x40)[idx]);
            G10_GP_PAYLOAD_ARR(data, 0x40)[idx] = 0;
        }
        G10_GsFree(G10_GP_PAYLOAD_PTR(data, 0x3c));
        G10_GP_PAYLOAD_PTR(data, 0x3c) = 0;
        G10_GsFree(G10_GP_PAYLOAD_PTR(data, 0x40));
        G10_GP_PAYLOAD_PTR(data, 0x40) = 0;
    } else if (node->type == 4) {
        char *data = node->payload;
        G10_GsFree(G10_GP_PAYLOAD_PTR(data, 12));
        G10_GP_PAYLOAD_PTR(data, 12) = 0;
    } else if (node->type == 7) {
        char *data = node->payload;
        if (G10_GP_PAYLOAD_PTR(data, 16)) {
            G10_GsFree(G10_GP_PAYLOAD_PTR(data, 16));
            G10_GP_PAYLOAD_PTR(data, 16) = 0;
        }
    } else if (node->type == 8) {
        char *data = node->payload;
        if (G10_GP_PAYLOAD_PTR(data, 8)) {
            G10_GsFree(G10_GP_PAYLOAD_PTR(data, 8));
            G10_GP_PAYLOAD_PTR(data, 8) = 0;
        }
    } else if (node->type == 9) {
        char *data = node->payload;
        int idx;
        for (idx = 0; idx < G10_GP_PAYLOAD_INT(data, 4); ++idx) {
            G10_GsFree(G10_GP_PAYLOAD_ARR(data, 8)[idx]);
            G10_GP_PAYLOAD_ARR(data, 8)[idx] = 0;
        }
        G10_GsFree(G10_GP_PAYLOAD_PTR(data, 8));
        G10_GP_PAYLOAD_PTR(data, 8) = 0;
    } else if (node->type == 12)
        GpBuddy_RemoveProfile(conn, G10_GP_PAYLOAD_INT(node->payload, 0), 0);
    else if (node->type == 13) {
        char *data = node->payload;
        if (G10_GP_PAYLOAD_PTR(data, 8)) {
            G10_GsFree(G10_GP_PAYLOAD_PTR(data, 8));
            G10_GP_PAYLOAD_PTR(data, 8) = 0;
        }
    } else if (node->type == 14) {
        char *data = node->payload;
        if (G10_GP_PAYLOAD_INT(data, 12)) {
            int idx;
            for (idx = 0; idx < G10_GP_PAYLOAD_INT(data, 12); ++idx) {
                G10_GsFree(G10_GP_PAYLOAD_ARR(data, 4)[idx]);
                G10_GP_PAYLOAD_ARR(data, 4)[idx] = 0;
                G10_GsFree(G10_GP_PAYLOAD_ARR(data, 8)[idx]);
                G10_GP_PAYLOAD_ARR(data, 8)[idx] = 0;
            }
            G10_GsFree(G10_GP_PAYLOAD_PTR(data, 4));
            G10_GP_PAYLOAD_PTR(data, 4) = 0;
            G10_GsFree(G10_GP_PAYLOAD_PTR(data, 8));
            G10_GP_PAYLOAD_PTR(data, 8) = 0;
        }
    }
    G10_GsFree(node->payload);
    node->payload = 0;
    G10_GsFree(node);
}
