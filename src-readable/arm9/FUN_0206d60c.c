// FUN_0206d60c - readable. matched: src/arm9/FUN_0206d60c.c
//
// Builds the stage encounter group, spawn, and member tables from stage
// area definitions, shuffles member spawn slots within non-boss groups,
// and flags a quota of random members/spawns/groups as rare drops.

#include "psz_arm9_final_c.h"

#ifdef __cplusplus
extern "C" {
#endif

void SpawnMgr_BuildTables(FcSpawnMgr *mgr, FcSpawnBuildCtx *build)
{
    int area_info[5];
    char table_name[9];
    int shuffle[8];

    FC_StageObjMgrLock(FC_StageObjMgr);
    int final_info[5];
    void *tables[2];
    int used[2];
    int group_count, total, special_at;
    int *spawn_count;
    FcSpawnGroup *group;
    int spawn_index = 0;
    FcSpawnPack *pack;
    int pack_cnt, member_index;
    int group_count2 = 0;
    FcSpawnGroup *group_it;
    int spawn_cnt2;
    FcSpawnEntry *spawn_it;
    int quota, selected, first_member, member_sum;
    int *member_count;
    int group_idx, enabled, idx, area_mode, enemy_id, enemy_kind;
    u32 bank;
    FcSpawnEntry *spawn;
    FcSpawnMember *member;

    {
        group_count = build->count;
        spawn_count = build->spawn_count;
        *spawn_count = 0;
        member_count = build->member_count;
        *member_count = 0;
        for (group_idx = 0; group_idx < group_count; group_idx++) {
            enabled = FC_StageObjGroupEnabled(FC_StageObjMgr, group_idx);
            FC_StageAreaReadInfo(area_info, FC_StageAreaMgr, FC_AS_S8(group_idx));
            FC_SpawnFormatBaseName(area_info, table_name);
            tables[0] = FC_StageObjFindTable(FC_StageObjMgr, table_name, 0);
            FC_Snprintf(table_name, 9, FC_SpawnNameFmt, area_info[0]);
            tables[1] = FC_StageObjFindTable(FC_StageObjMgr, table_name, 1);
            if (!tables[0])
                enabled = 0;
            total = 0;
            if (enabled > 0)
                total = FC_SpawnCountPacks(mgr, tables[0]);
            special_at = -1;
            if (total > 0 && FC_StageAreaHasSpecial(FC_StageAreaMgr, group_idx) && tables[1]) {
                special_at = total;
                total++;
            }
            for (idx = 0; idx < 2; idx++)
                used[idx] = 0;
            group = &build->groups[group_idx];
            group->first = FC_AS_S16(*spawn_count);
            group->count = FC_AS_S8(total);
            group->state = 0;
            group->selected = -1;
            if (total <= 0)
                group->first = 0;
            area_mode = FC_StageAreaGetMode(FC_StageAreaMgr, group_idx);
            for (spawn_index = 0; spawn_index < total; spawn_index++, (*spawn_count)++) {
                bank = (special_at == spawn_index);
                used[bank] = 1;
                pack = FC_SpawnSelectPack(mgr, tables[bank], bank, area_mode);
                pack_cnt = pack->count;
                spawn = &build->spawns[*spawn_count];
                spawn->group = FC_AS_S8(group_idx);
                spawn->first = FC_AS_S16(*member_count);
                spawn->count = FC_AS_S8(pack_cnt);
                spawn->option0 = FC_AS_S8(pack->option0);
                spawn->option1 = FC_AS_S8(pack->option1);
                spawn->special = FC_AS_S8(bank);
                spawn->max_kind = 0;
                for (member_index = 0; member_index < pack_cnt; member_index++, (*member_count)++) {
                    enemy_id = pack->ids[member_index];
                    member = &build->members[*member_count];
                    member->id = FC_AS_S8(enemy_id);
                    member->group = FC_AS_S16(*spawn_count);
                    member->slot = FC_AS_S8(member_index);
                    enemy_kind = FC_EnemyGetKind(enemy_id);
                    if (spawn->max_kind < enemy_kind)
                        spawn->max_kind = FC_AS_S8(enemy_kind);
                    if (enemy_kind == 3)
                        group->flags |= 4;
                }
            }
            for (idx = 0; idx < 2; idx++)
                if (!used[idx])
                    group->missing |= FC_BIT_SHIFT(idx);
        }
    }
    {
        group_count2 = *mgr->group_count;
        for (int grp_idx = 0; grp_idx < group_count2; grp_idx++) {
            group_it = &mgr->groups[grp_idx];
            if (!FC_SELECT_BOOL(group_it->flags & 4)) {
                spawn_cnt2 = group_it->count;
                for (int sp_idx = 0; sp_idx < spawn_cnt2; sp_idx++) {
                    spawn_it = &mgr->spawns[group_it->first + sp_idx];
                    for (int slot_idx = 0; slot_idx < 8; slot_idx++)
                        shuffle[slot_idx] = slot_idx;
                    for (int slot_idx = 0; slot_idx < 8; slot_idx++) {
                        int pick_idx = FC_RngNextBound(FC_RngGetInstance(), 8);
                        int prev_slot = shuffle[slot_idx];
                        shuffle[slot_idx] = shuffle[pick_idx];
                        shuffle[pick_idx] = prev_slot;
                    }
                    int mem_cnt = spawn_it->count;
                    for (int mem_idx = 0; mem_idx < mem_cnt; mem_idx++)
                        mgr->members[spawn_it->first + mem_idx].slot = FC_AS_S8(shuffle[mem_idx]);
                }
            }
        }
    }
    {
        FC_StageAreaReadInfo(final_info, FC_StageAreaMgr, 0);
        quota = mgr->quotas[final_info[1]];
        int total_groups = *mgr->group_count;
        int *order = FC_AS_INT_PTR(FC_NewArray(total_groups * 4));
        for (int ord_idx = 0; ord_idx < total_groups; ord_idx++)
            order[ord_idx] = ord_idx;
        for (int ord_idx = 0; ord_idx < total_groups; ord_idx++) {
            int swap_idx = FC_RngNextBound(FC_RngGetInstance(), total_groups);
            int prev_val = order[ord_idx];
            order[ord_idx] = order[swap_idx];
            order[swap_idx] = prev_val;
        }
        selected = 0;
        for (int ord_idx = 0; ord_idx < total_groups; ord_idx++) {
            if (selected >= quota)
                break;
            FcSpawnGroup *cur_group = &mgr->groups[order[ord_idx]];
            int cur_cnt = cur_group->count;
            if (cur_cnt <= 0)
                continue;
            if (FC_SELECT_BOOL(cur_group->flags & 4))
                continue;
            first_member = -1;
            member_sum = 0;
            for (int sub_idx = 0; sub_idx < cur_cnt; sub_idx++) {
                FcSpawnEntry *cur_spawn = &mgr->spawns[cur_group->first + sub_idx];
                member_sum += cur_spawn->count;
                if (first_member < 0)
                    first_member = cur_spawn->first;
            }
            int pick_mem = FC_RngNextBound(FC_RngGetInstance(), member_sum);
            FcSpawnMember *chosen_mem = &mgr->members[first_member + pick_mem];
            FcSpawnEntry *chosen_spawn = &mgr->spawns[chosen_mem->group];
            chosen_mem->flags |= 2;
            chosen_spawn->flags |= 2;
            cur_group->flags |= 2;
            selected++;
        }
        if (order)
            FC_DeleteArray(order);
    }
    FC_StageObjMgrUnlock(FC_StageObjMgr);
}

#ifdef __cplusplus
}
#endif
