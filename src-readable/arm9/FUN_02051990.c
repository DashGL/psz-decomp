// FUN_02051990 - readable. matched: src/arm9/FUN_02051990.c
/* Validate and unpack a network enemy-sync packet, updating up to 8 enemies' HP, position, status, AI state, and extras. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemySyncMgr_ApplyPacket(G9EnemySyncMgr *mgr, G9EnemySyncPacket *packet)
{
    G9EnemySyncState *sync_state = mgr->state;
    s32 is_active = 0;
    if (sync_state)
        is_active = (sync_state->sync_mode == G9_ENEMY_SYNC_ACTIVE_STATE);
    if (!is_active)
        return;
    if (packet->zone_id != G9AreaSync_GetZoneId(g_G9AreaSyncBuf))
        return;
    sync_state = mgr->state;
    if (sync_state->sync_token != packet->sync_token || packet->entry_count > G9_ENEMY_SYNC_MAX_ENTRIES)
        return;
    if (packet->area_idx == mgr->area_idx) {
        G9Vec3Union sync_pos;
        s32 entry_idx = 0;
        u32 actor_id;
        G9EnemySyncContext *enemy_ctx;
        for (; entry_idx < packet->entry_count; entry_idx++) {
            G9EnemySyncEntry *entry = G9_AS_SYNC_ENTRY(packet->payload);
            for (s32 step = 0; step < entry_idx; step++)
                entry = G9_NEXT_SYNC_ENTRY(entry);
            actor_id = entry->actor_id;
            s32 slot_idx = G9EnemySync_FindSlotById(mgr, actor_id);
            if (slot_idx >= 0) {
                G9SyncEnemyObj *enemy = mgr->state->enemies[slot_idx];
                if (enemy && actor_id == enemy->actor_id) {
                    enemy_ctx = enemy->ctx;
                    enemy->hp_val = entry->hp_val;
                    sync_pos.x = entry->pos_x;
                    sync_pos.y = 0;
                    sync_pos.z = entry->pos_z;
                    enemy->pos = sync_pos;
                    G9StatusBuf_Write(enemy->status_buf, entry->status_data);
                    G9EnemySync_ApplyAiState(enemy_ctx->ai_state_buf, entry->ai_data);
                    if (entry->extra_len > 0)
                        enemy->ApplyExtraSync(entry->extra_payload);
                }
            }
        }
        mgr->state->sync_done = 1;
    }
    s32 ack_limit = G9Party_GetMemberCount() - 1;
    sync_state = mgr->state;
    sync_state->ack_count++;
    sync_state = mgr->state;
    if (sync_state->ack_count >= ack_limit)
        sync_state->sync_done = 1;
}

#ifdef __cplusplus
}
#endif
