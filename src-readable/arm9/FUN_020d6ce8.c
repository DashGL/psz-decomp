// FUN_020d6ce8 - readable. matched: src/arm9/FUN_020d6ce8.c
/* Build the next split-response QR2 packet across server, player, and team key sections and set the final-packet bit. */
#include "psz_arm9_final_d.h"

int FdQr2_BuildSplitPacket(FdQr2Rec *qrec, FdQr2Buffer *buf, FdQr2SplitState *state)
{
    int key_id, seq_offset;

    if (state->section >= FD_QR2_KEY_MAX)
        return 0;
    if (0x578 - buf->len < 32)
        return 0;
    FdQr2_BufAddStr(buf, FdQr2_SplitPrefixDat);
    seq_offset = buf->len++;
    buf->buf[seq_offset] = FD_AS_U8(state->sequence++);
    while (state->section < FD_QR2_KEY_MAX) {
        if (state->key_count == 0)
            qrec->key_list_cb(state->section, state->keys, qrec->udata);
        if (state->num_rows == 0 && state->section != FD_QR2_KEY_SERVER)
            state->num_rows = qrec->count_cb(state->section, qrec->udata);
        if (0x578 - buf->len < 100)
            return 1;
        buf->buf[buf->len++] = FD_AS_U8(state->section);
        while (state->key_idx < state->key_count) {
            key_id = state->keys[state->key_idx];
            if (!FdQr2_BufAddStr(buf, FdQr2_KeyNameTableDat[key_id]))
                return 1;
            if (state->section == FD_QR2_KEY_SERVER) {
                qrec->server_key_cb(key_id, buf, qrec->udata);
                if (0x578 - buf->len < 1)
                    return 1;
            } else {
                if (0x578 - buf->len < 1)
                    return 1;
                buf->buf[buf->len++] = FD_AS_U8(state->cur_row);
                while (state->cur_row < state->num_rows) {
                    if (state->section == FD_QR2_KEY_PLAYER)
                        qrec->player_key_cb(key_id, state->cur_row, buf, qrec->udata);
                    else if (state->section == FD_QR2_KEY_TEAM)
                        qrec->team_key_cb(key_id, state->cur_row, buf, qrec->udata);
                    if (0x578 - buf->len < 1)
                        return 1;
                    state->cur_row++;
                }
                if (0x578 - buf->len > 0)
                    buf->buf[buf->len++] = 0;
            }
            state->key_idx++;
            state->cur_row = 0;
        }
        if (0x578 - buf->len > 0)
            buf->buf[buf->len++] = 0;
        state->section++;
        state->key_idx = 0;
        state->num_rows = 0;
        state->cur_row = 0;
        state->key_count = 0;
    }
    buf->buf[seq_offset] |= 0x80;
    return 1;
}
