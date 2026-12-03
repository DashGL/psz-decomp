// FUN_020cc280 - readable. matched: src/arm9/FUN_020cc280.c
/* Build and queue a GameSpy GP new-user registration command with encrypted password and optional XOR-encoded CD key. */
#include "psz_game_v10.h"

int GpConn_SendNewUser(G10GpConn *conn, const G10GpConnectData *req)
{
    G10GpConnInner *inner = conn->inner;
    char enc_pass[45], mixed_key[65], b64_key[90];
    u32 key_len, idx;

    G10_GpEncryptPassword(inner->password, enc_pass);
    G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagNewUser);
    G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagEmail);
    G10_GpBufAppendStr(conn, &inner->send_buf, inner->email);
    G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagNick);
    G10_GpBufAppendStr(conn, &inner->send_buf, inner->nick);
    G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagPassEnc);
    G10_GpBufAppendStr(conn, &inner->send_buf, enc_pass);
    G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagProductId);
    G10_GpBufAppendInt(conn, &inner->send_buf, inner->product_id);
    G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagGameName);
    G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpGameNameStr);
    G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagNamespaceId);
    G10_GpBufAppendInt(conn, &inner->send_buf, inner->namespace_id);
    G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagUniquenick);
    G10_GpBufAppendStr(conn, &inner->send_buf, inner->uniquenick);
    if (req->cdkey[0]) {
        key_len = G10_StrLen(req->cdkey);
        G10_GsSeedRng(G10_GP_CDKEY_RNG_SEED);
        for (idx = 0; idx < key_len; ++idx) {
            s8 mask_byte = G10_AS_S8(G10_GsRandRange(0, 255));
            mixed_key[idx] = mask_byte ^ req->cdkey[idx];
        }
        mixed_key[idx] = 0;
        G10_GsBase64Encode(mixed_key, b64_key, key_len, 1);
        G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagCdKeyEnc);
        G10_GpBufAppendStr(conn, &inner->send_buf, b64_key);
    }
    G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagPartnerId);
    G10_GpBufAppendInt(conn, &inner->send_buf, inner->partner_id);
    G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagNewUserId);
    G10_GpBufAppendStr(conn, &inner->send_buf, G10_GpTagFinal);
    return G10_GP_RESULT_OK;
}
