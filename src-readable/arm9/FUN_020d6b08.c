// FUN_020d6b08 - readable. matched: src/arm9/FUN_020d6b08.c
/* Serialize requested QR2 server, player, or team key values into a response buffer using the registered callbacks. */
#include "psz_arm9_final_d.h"

void FdQr2_ProcessQueryKeys(FdQr2Rec *qrec, FdQr2Buffer *buf, FdQr2KeyType key_type, int key_count, u8 *keys)
{
    FdQr2KeyList all_keys;
    u16 be_count;
    int num_rows, row_idx, prev_len_a, prev_len_b, key_idx;
    char *key_name;

    all_keys.count = 0;
    if (key_count == 0)
        return;
    if (FD_AS_U32(key_type - 1) <= 1) {
        if (FD_AS_U32(0x578 - buf->len) < 2)
            return;
        num_rows = qrec->count_cb(key_type, qrec->udata);
        be_count = FD_HTONS(num_rows);
        {
            int pos = buf->len;
            u8 *dst = FD_AS_U8_PTR(buf->buf) + pos;
            u8 *src = FD_AS_U8_PTR(&be_count);
            dst[0] = src[0];
            dst[1] = src[1];
            buf->len += 2;
        }
    } else
        num_rows = 1;
    if (key_count == 255) {
        qrec->key_list_cb(key_type, &all_keys, qrec->udata);
        for (key_idx = 0; key_idx < all_keys.count; ++key_idx) {
            key_name = FdQr2_KeyNameTableDat[all_keys.keys[key_idx]];
            if (!key_name)
                key_name = FdQr2_EmptyKeyNameDat;
            FdQr2_BufAddStr(buf, key_name);
            if (key_type == FD_QR2_KEY_SERVER) {
                prev_len_a = buf->len;
                qrec->server_key_cb(all_keys.keys[key_idx], buf, qrec->udata);
                if (prev_len_a == buf->len)
                    FdQr2_BufAddStr(buf, FdQr2_EmptyValDat);
            }
        }
        if (0x578 - buf->len < 1)
            return;
        {
            int pos = buf->len;
            buf->len = pos + 1;
            buf->buf[pos] = 0;
        }
        key_count = all_keys.count;
        keys = all_keys.keys;
        if (key_type == FD_QR2_KEY_SERVER)
            return;
    }
    for (row_idx = 0; row_idx < num_rows; ++row_idx) {
        for (key_idx = 0; key_idx < key_count; ++key_idx) {
            prev_len_b = buf->len;
            if (key_type == FD_QR2_KEY_SERVER)
                qrec->server_key_cb(keys[key_idx], buf, qrec->udata);
            else if (key_type == FD_QR2_KEY_PLAYER)
                qrec->player_key_cb(keys[key_idx], row_idx, buf, qrec->udata);
            else if (key_type == FD_QR2_KEY_TEAM)
                qrec->team_key_cb(keys[key_idx], row_idx, buf, qrec->udata);
            if (prev_len_b == buf->len)
                FdQr2_BufAddStr(buf, FdQr2_EmptyValDat);
        }
    }
}
