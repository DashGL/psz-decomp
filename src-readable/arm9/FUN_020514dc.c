// FUN_020514dc - readable. matched: src/arm9/FUN_020514dc.c
/* Handle a network enemy-kill packet: update wave/group clear masks, award EXP, and trigger death callbacks. */
#define FB_SELF_020514DC
#include "psz_arm9_final_b.h"

#ifdef __cplusplus
extern "C" {
#endif

void EnemyWave_HandleKillPacket(FbWaveManager *manager, FbKillPacket *packet)
{
    FbKillPayload *payload = &packet->payload;
    u32 killer_id = packet->payload.owner;
    int was_dead, group_cleared, entry_idx, group_idx;
    FbWaveGroup *other_group;
    u32 epoch, entity_key;
    int all_cleared, parts_clear[2];
    FbWaveEntry *entry;
    FbWaveGroup *group;
    FbWaveParent *parent;

    entity_key = packet->entity_key;
    epoch = packet->epoch;

    if (*manager->epoch_ptr != epoch)
        return;
    entry = FbWaveMgr_FindEntry(manager, entity_key);
    if (!entry)
        return;

    group = &manager->groups[entry->group_idx];
    parent = &manager->parents[group->parent_idx];

    was_dead = 0;
    if (entry->flags & 1)
        was_dead = 1;
    entry->flags |= 1;

    group_cleared = 1;
    for (entry_idx = 0; entry_idx < group->entry_count; entry_idx++) {
        if (FbWaveEntry_IsAlive(&manager->entries[group->first_entry + entry_idx])) {
            group_cleared = 0;
            break;
        }
    }
    if (group_cleared) {
        parent->clear_flag = -1;
        group->clear_flag |= 1;
    }

    all_cleared = 1;
    for (int part_i = 0; part_i < 2; part_i++)
        parts_clear[part_i] = 1;
    for (group_idx = 0; group_idx < parent->group_count; group_idx++) {
        other_group = &manager->groups[parent->first_group + group_idx];
        if (FbWaveGroup_IsAlive(other_group)) {
            all_cleared = 0;
            parts_clear[other_group->part_idx] = 0;
        }
    }
    if (all_cleared)
        parent->complete_flag |= 1;

    s8 prev_mask = parent->part_mask;
    for (int part_i = 0; part_i < 2; part_i++) {
        if (parts_clear[part_i])
            parent->part_mask |= (1 << part_i);
    }
    if (parent->part_mask != prev_mask)
        FbWaveMgr_OnParentMaskChanged(manager, epoch, group->parent_idx);

    if (!was_dead) {
        FbKillEntity *entity = FB_AS_KILL_ENTITY(FbEntity_GetActorBody(FbEntityRegistry_Find(g_FbEntityRegistry, entity_key)));
        if (!entity || fb_kill_is_bit(entity->flags, 1))
            return;

        FbBuffMgr_ClearAll(entity->buff_mgr);

        {
            u32 kind = packet->kind;
            u32 mode = packet->mode;

            FbEnemy_OnHitFootstepOrKillFx(entity, payload->hit_part, kind, mode, killer_id == FbNetSession_GetLocalOwnerId(g_FbNetSessionPtr));
        }

        if (!fb_kill_to_bool(packet->no_num)) {
            if (fb_kill_to_bool(packet->is_ik))
                FbEnemy_OnInstantKill(entity);
            else
                FbEnemy_ShowFloatingNumber(entity, packet->amount, 2, payload->hit_part);
        }

        FbKillStats *stats = &entity->stats;
        FbKillPlayer *player = g_FbLocalPlayerObj;
        if (player && !FbPlayer_IsInCombat(player)) {
            int exp_gain;

            if (FbPlayer_GetPartyRole(payload->owner) - 1 <= 1)
                exp_gain = stats->exp_val;
            else
                exp_gain = FB_EXP_SHARE_SCALE(stats->exp_val);
            if (player->level < 100) {
                player->AddExp(FB_S16(exp_gain));
                FbEnemy_ShowFloatingNumber(entity, exp_gain, 8, payload->hit_part);
            } else
                FbEnemy_ShowFloatingNumber(entity, 0, 6, payload->hit_part);
        }

        FbKillChild *child = entity->child;
        child->flags |= 2;
        FB_KILL_CHILD_ON_DEAD(child, payload);
        FbQuest_RecordEnemyKill(**entity->species_ptr);
    }
}

#ifdef __cplusplus
}
#endif
