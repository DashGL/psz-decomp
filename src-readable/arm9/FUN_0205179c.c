// FUN_0205179c - readable. matched: src/arm9/FUN_0205179c.c
/* Pack up to 8 active enemy states plus variable extra sync payloads into an allocated network packet and send it. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemySyncMgr_BuildAndSend(G9EnemySyncSendMgr *mgr, G9SyncReqPacket *request)
{
    G9SyncSendRecord records[G9_ENEMY_SYNC_MAX_ENTRIES];
    u8 fallback[G9_ENEMY_SYNC_PKT_HDR_SZ];
    G9EnemySyncSendState *sync_state;
    if (request->area_idx == mgr->area_idx && (sync_state = mgr->state) && sync_state->sync_mode == G9_ENEMY_SYNC_SEND_STATE) {
        s32 total_extra, out_idx, extra_len, rec_count, slot_idx;
        u8 *ai_ctx;
        s8 *packet, *cursor;
        rec_count = 0;
        total_extra = 0;
        for (slot_idx = 0; slot_idx < G9_ENEMY_SYNC_MAX_ENTRIES; slot_idx++) {
            G9SyncSendEnemyObj *enemy = mgr->state->enemies[slot_idx];
            if (enemy) {
                G9SyncSendRecord *rec;
                VecFx32 *pos = &enemy->pos;
                ai_ctx = enemy->ctx->ai_state_buf;
                rec = &records[rec_count++];
                rec->actor_id = enemy->actor_id;
                rec->hp_val = G9_AS_S16(enemy->hp_val);
                rec->pos_x = G9_AS_U32(pos->x);
                rec->pos_z = G9_AS_U32(pos->z);
                G9StatusBuf_Read(enemy->status_buf, &rec->status);
                G9EnemySync_ApplyAiState(&rec->ai_tail, ai_ctx);
                rec->slot_idx = G9_AS_S8(slot_idx);
                rec->extra_len = G9_AS_S8(extra_len = enemy->GetExtraSyncSize());
                total_extra += extra_len;
            }
        }
        packet = G9_AS_S8_PTR(G9Heap_AllocAligned(G9_AS_U32(rec_count) * G9_ENEMY_SYNC_REC_SZ
                                                  + G9_ENEMY_SYNC_PKT_HDR_SZ + G9_AS_U32(total_extra),
                                                  G9_ENEMY_SYNC_PKT_ALIGN));
        G9EnemySyncPkt_InitHdr(packet, rec_count, total_extra);
        packet[4] = request->dest_slot;
        packet[5] = G9_AS_S8(mgr->area_idx);
        G9_PKT_HDR_TOKEN(packet) = request->sync_token;
        G9SyncSendRecord *rec = records;
        cursor = packet + G9_ENEMY_SYNC_PKT_HDR_SZ;
        for (out_idx = 0; out_idx < rec_count; out_idx++, rec++) {
            G9EnemySyncEntry *dst = G9_AS_SYNC_ENTRY(cursor);
            dst->actor_id = rec->actor_id;
            dst->hp_val = rec->hp_val;
            dst->extra_len = rec->extra_len;
            dst->pad_07 = rec->slot_idx;
            dst->pos_x = G9_AS_S32(rec->pos_x);
            dst->pos_z = G9_AS_S32(rec->pos_z);
            G9_WRITE_SYNC_BODY(cursor, rec->status);
            G9_WRITE_SYNC_TAIL(cursor, rec->ai_tail);
            extra_len = rec->extra_len;
            if (extra_len > 0) {
                G9SyncSendEnemyObj *enemy = mgr->state->enemies[rec->slot_idx];
                cursor += G9_ENEMY_SYNC_REC_SZ;
                enemy->WriteExtraSync(cursor);
                cursor += extra_len;
            } else
                cursor += G9_ENEMY_SYNC_REC_SZ;
        }
        G9NetMsg_SendHeal(packet);
        psz_delete_array(packet);
    } else {
        fallback[0] = 1;
        fallback[1] = 0;
        fallback[2] = 0;
        fallback[3] = 0;
        G9EnemySyncPkt_InitHdr(fallback, 0, 0);
        G9NetMsg_SendHeal(fallback);
    }
}

#ifdef __cplusplus
}
#endif
