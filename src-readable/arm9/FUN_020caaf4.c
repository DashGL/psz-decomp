// FUN_020caaf4 - readable. matched: src/arm9/FUN_020caaf4.c
//
// Parses a GameSpy GP peer `\keys\` response message: Base64-decodes each
// key/value pair, caches them in the buddy profile's KV table, and invokes
// the pending peer GET_KEYS operation callback before removing the op.

#include "psz_game_v10.h"

int GpPeer_HandleKeysResponse(void *conn, G10GpPeerNode *peer, const char *msg)
{
    char key[512], value[512], decoded_key[512], decoded_value[512];
    G10GpProfileNode *profile;
    G10GpPeerOp *op;

    if (!G10_GpLookupProfile(conn, peer->profile_id, &profile)) {
        G10_GpSetErrorString(conn, G10_GpErrBuddyMissingDat);
        return 2;
    }

    if (G10_StrCmp(msg, G10_GpTagKeysNone) == 0) {
        op = peer->peer_ops;
        while (op) {
            if (op->op_type == G10_GP_PEER_OP_GET_KEYS)
                break;
            op = op->next;
        }
        if (!op)
            return 0;
        if (op->op_type == G10_GP_PEER_OP_GET_KEYS && op->callback_fn) {
            G10GpCallbackPair cb;
            G10GpKeysArg *arg = G10_GsMalloc(sizeof(G10GpKeysArg));

            cb.callback_fn = op->callback_fn;
            cb.user_data = op->user_data;
            arg->keys = 0;
            arg->num = 0;
            arg->values = 0;
            arg->profile_id = peer->profile_id;
            G10_GpEnqueueCallback(conn, cb, arg, 0, 0);
            G10_GpPeerRemoveOp(peer, op);
        }
    } else {
        int dec_len = 0;
        int cursor = 0;
        int exists = 0;
        int num_keys;

        G10_GpReadNextKv(conn, msg, &cursor, key, value);
        if (G10_StrCmp(key, G10_GpTagKeysHeader)) {
            G10_GpSetErrorCode(conn, 1, G10_GpErrKeysBadResp);
            G10_GpReportError(conn, 3, 0);
            return 3;
        }

        num_keys = G10_Atoi(value);
        if (num_keys == 0) {
            op = peer->peer_ops;
            while (op) {
                if (op->op_type == G10_GP_PEER_OP_GET_KEYS)
                    break;
                op = op->next;
            }
            if (!op)
                return 0;
            if (op->op_type == G10_GP_PEER_OP_GET_KEYS && op->callback_fn) {
                G10GpCallbackPair cb;
                G10GpKeysArg *arg = G10_GsMalloc(sizeof(G10GpKeysArg));

                cb.callback_fn = op->callback_fn;
                cb.user_data = op->user_data;
                arg->keys = 0;
                arg->num = 0;
                arg->values = 0;
                arg->profile_id = peer->profile_id;
                G10_GpEnqueueCallback(conn, cb, arg, 0, 0);
                G10_GpPeerRemoveOp(peer, op);
            }
        } else {
            int idx;
            char **keys = G10_GsMalloc(num_keys * 4);
            char **values = G10_GsMalloc(num_keys * 4);

            for (idx = 0; idx < num_keys; idx++) {
                G10_GpReadNextKv(conn, msg, &cursor, key, value);
                GsBase64_Decode(key, decoded_key, G10_StrLen(key), &dec_len, 2);
                decoded_key[dec_len] = 0;
                GsBase64_Decode(value, decoded_value, G10_StrLen(value), &dec_len, 2);
                decoded_value[dec_len] = 0;
                keys[idx] = G10_GsStrDup(decoded_key);
                values[idx] = G10_GsStrDup(decoded_value);
                if (G10_GpKvFindKey(conn, profile->info->kv_table, decoded_key, &exists) == 0 && exists == 0)
                    G10_GpKvInsert(conn, profile->info->kv_table, decoded_key, decoded_value);
                else
                    G10_GpKvUpdate(conn, profile->info->kv_table, decoded_key, decoded_value);
            }

            op = peer->peer_ops;
            while (op) {
                if (op->op_type == G10_GP_PEER_OP_GET_KEYS)
                    break;
                op = op->next;
            }
            if (!op)
                return 0;
            if (op->op_type == G10_GP_PEER_OP_GET_KEYS && op->callback_fn) {
                G10GpCallbackPair cb;
                G10GpKeysArg *arg = G10_GsMalloc(sizeof(G10GpKeysArg));

                cb.callback_fn = op->callback_fn;
                cb.user_data = op->user_data;
                arg->num = num_keys;
                arg->keys = keys;
                arg->values = values;
                arg->profile_id = peer->profile_id;
                G10_GpEnqueueCallback(conn, cb, arg, 0, 0xe);
                G10_GpPeerRemoveOp(peer, op);
            }
        }
    }

    return 0;
}
