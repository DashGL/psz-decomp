// FUN_0204492c - readable. matched: src/arm9/FUN_0204492c.c
/* Scan active collision overlaps on a collider box, updating its hit mask and recording player hits. */
#include <psz_stage_v5.h>

void ColliderBox_ScanHitsV5(ColBoxObjV5 *box)
{
    ColHitNodeV5 *hit_node;

    box->hit_mask = 0;
    box->hit_count = 0;
    hit_node = ColMgr_GetHitListV5(BoneMgr_GetInstanceV5(), box->handle);
    for (; hit_node; hit_node = hit_node->next) {
        ColHitPayloadV5 *payload = &hit_node->payload;
        if (payload) {
            u32 owner_id = payload->owner_id;
            if (ActorId_IsPlayerV5(owner_id)) {
                if (payload->owner_kind == COL_SENSOR_ENEMY_KIND) {
                    s32 hit_bit;
                    s32 party_kind;
                    if ((box->sensor_flags & COL_SENSOR_FLAG_ACTIVE)
                        && !(payload->hit_flags & COL_SENSOR_FLAG_ACTIVE))
                        continue;
                    hit_bit = 0;
                    party_kind = ActorId_GetPartyKindV5(owner_id);
                    if (party_kind == 1)
                        hit_bit = COL_SENSOR_HIT_PLAYER;
                    else if (party_kind == 3)
                        hit_bit = COL_SENSOR_HIT_NPC;
                    if (hit_bit)
                        box->hit_mask |= hit_bit;
                    ColliderBox_RecordHitV5(box, owner_id);
                }
            } else if (ActorId_IsEnemyV5(owner_id)) {
                if ((box->sensor_flags & COL_SENSOR_FLAG_ACTIVE)
                    && !(payload->hit_flags & COL_SENSOR_FLAG_ACTIVE))
                    continue;
                box->hit_mask |= COL_SENSOR_HIT_OBJECT;
            }
        }
    }
}
