// FUN_02099f50 - readable. matched: src/arm9/FUN_02099f50.c
//
// Evaluates a stage hazard hit volume: in mode 0 tests overlapping contacts
// against cone angle, target masks, and per-key hit cooldowns; in mode 1
// periodically damages all valid entities; then ticks hit cooldown timers.

#include "psz_arm9_final_c.h"

void HitVolume_Update(FcHitVolume *vol)
{
    VecFx32 delta, normal;
    FcVec2XZ contact_pt, seed;
    void *actor;
    int changed;
    FcContactNodeFull *node;
    int *type_ptr = 0;
    u16 angle;
    int valid, participant, valid2, source, damage;

    source = vol->source;
    damage = 0;
    vol->hit_bits = 0;
    changed = 0;
    node = FC_AS_CONTACT_NODE_FULL(FC_ColMgrGetContacts(FC_ColMgrGetInstance(), vol->id));

    switch (vol->mode) {
    case 0:
        seed = FC_DefaultContactPt;
        while (node) {
            FcContactRecordFull *record = &node->record;
            if (record) {
                int target_id, hit_key, slot_idx, hit_kind;
                type_ptr = &record->contact_type;
                target_id = record->target_id;
                contact_pt = seed;
                FC_ColShapeReadCenter(record->shape_ctx, &contact_pt);
                {
                    VecFx32 *origin = &vol->origin;
                    delta.x = contact_pt.x - origin->x;
                    delta.y = 0;
                    delta.z = contact_pt.z - origin->z;
                }
                normal = delta;
                if (normal.x || normal.y || normal.z)
                    VEC_Normalize(&normal, &normal);
                angle = FC_AS_U16(vol->yaw - FC_Atan2Fx(normal.x, normal.z));
                if (angle >= 0x8000)
                    angle = FC_AS_U16(0x10000 - angle);
                valid = 0;
                if (FC_ActorIdIsPlayer(target_id)) {
                    actor = FC_EntityAsActor(FC_EntityTableLookup(FC_EntityTableMgr, target_id));
                    if (actor) {
                        if (FC_ActorIsAliveTarget(actor))
                            valid = 1;
                        else if (FC_ActorIsPlayerKind(actor) && FC_ActorIsDead(actor) && (vol->flags & 8))
                            valid = 1;
                    }
                }
                if (FC_ActorIdIsEnemy(target_id) && FC_FieldIsHost(FC_FieldSessionState)) {
                    void *enemy = FC_EntityAsEnemy(FC_EntityTableLookup(FC_EntityTableMgr, target_id));
                    if (enemy && vol->filter_mode == 1 && FC_EntityGetClassId(enemy) == 0x180)
                        break;
                }
                if (FC_AS_INT(angle) <= FC_AS_INT(FC_AS_UINT(vol->cone) >> 1) || vol->cone == 0) {
                    if ((FC_ActorIdIsPlayer(target_id) && (vol->target_mask & 1) && *type_ptr == 5 && valid)
                        || (FC_ActorIdIsEnemy(target_id) && (vol->target_mask & 2))) {
                        if ((record->contact_flags & 1) || (FC_ActorIdIsPlayer(target_id) && (vol->flags & 8))) {
                            hit_key = record->hit_key;
                            slot_idx = 0;
                            while (vol->keys[slot_idx] != -1) {
                                if (hit_key == vol->keys[slot_idx] || slot_idx >= 15)
                                    break;
                                slot_idx++;
                            }
                            if (slot_idx < 15 && vol->keys[slot_idx] == -1) {
                                vol->keys[slot_idx] = hit_key;
                                participant = record->target_id;
                                hit_kind = record->hit_kind;
                                if (FC_ActorIdIsPlayer(target_id) && target_id == FC_SessionGetLocalId(FC_FieldSessionState)) {
                                    damage = vol->dmg_self;
                                    FC_HitVolMarkTargetBit(vol, target_id);
                                } else if (FC_ActorIdIsPlayer(target_id) && target_id != FC_SessionGetLocalId(FC_FieldSessionState)) {
                                    damage = vol->dmg_other;
                                    FC_HitVolMarkTargetBit(vol, target_id);
                                } else if (FC_ActorIdIsEnemy(target_id))
                                    damage = vol->dmg_other;
                                FC_CombatApplyHit(source, damage, participant, hit_kind, 0);
                                if (vol->flags & 1) {
                                    changed |= 1;
                                    break;
                                } else
                                    changed |= 1;
                            }
                        }
                    }
                }
            }
            node = node->next;
        }
        break;
    case 1:
        vol->tick++;
        if (vol->tick > vol->interval) {
            int entity_id;
            vol->tick = 0;
            for (entity_id = 0; entity_id <= 515; entity_id++) {
                int allowed;
                valid2 = 0;
                if (FC_ActorIdIsPlayer(entity_id)) {
                    void *ent_actor = FC_EntityAsActor(FC_EntityTableLookup(FC_EntityTableMgr, entity_id));
                    if (ent_actor && FC_ActorIsAliveTarget(ent_actor))
                        valid2 = 1;
                }
                allowed = 0;
                if (FC_ActorIdIsEnemy(entity_id))
                    allowed = 1;
                else if (FC_PlayerGetSlotMode(entity_id) == 1 || FC_PlayerGetSlotMode(entity_id) == 3) {
                    if (FC_PlayerSlotActive(entity_id) && valid2)
                        allowed = 1;
                }
                if (allowed) {
                    if (FC_ActorIdIsPlayer(entity_id)) {
                        damage = vol->dmg_self;
                        FC_HitVolMarkTargetBit(vol, entity_id);
                    } else if (FC_ActorIdIsEnemy(entity_id))
                        damage = vol->dmg_other;
                    FC_CombatApplyHit(source, damage, entity_id, 0, 0);
                }
            }
        }
        break;
    }

    if (changed & 1)
        FC_HitVolOnContact(vol);
    if (vol->max_cooldown) {
        int slot_idx;
        for (slot_idx = 0; slot_idx < 15; slot_idx++) {
            if (vol->keys[slot_idx] == -1)
                break;
            vol->timers[slot_idx]++;
            if (vol->timers[slot_idx] > vol->max_cooldown) {
                int shift_idx;
                for (shift_idx = slot_idx; shift_idx < 14; shift_idx++) {
                    if (vol->keys[shift_idx] == -1)
                        break;
                    vol->keys[shift_idx] = vol->keys[shift_idx + 1];
                    vol->timers[shift_idx] = vol->timers[shift_idx + 1];
                }
            }
        }
    }
}
