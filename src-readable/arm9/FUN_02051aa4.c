// FUN_02051aa4 - readable. matched: src/arm9/FUN_02051aa4.c
/* Populate an enemy summary struct with its localized name, race/attribute metadata, and resistance values. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 EnemyInfo_QuerySummary(u32 unused_ctx, G9EnemyInfoOut *out_info, u32 enemy_id, u32 selector)
{
    G9EnemyQueryObj *enemy;
    G9Mem_Set(out_info, 0, G9_ENEMY_NAME_CLEAR_SIZE);
    enemy = G9_AS_ENEMY_QUERY_OBJ(G9EnemyHandle_Deref(G9EnemyMgr_LookupHandle(g_G9EnemyLookupMgr, enemy_id)));
    if (enemy) {
        s32 text_slot = G9Enemy_ResolveTextSlot(enemy, selector);
        if (text_slot >= 0) {
            void *text_mgr = g_G9TextTableMgr;
            s8 *src_name = G9TextMgr_GetString(text_mgr, enemy->GetNameTextId(text_slot));
            for (s32 char_idx = 0; char_idx < G9_ENEMY_NAME_MAX_CHARS; char_idx++) {
                if (src_name[char_idx] == 0)
                    break;
                out_info->name[char_idx] = src_name[char_idx];
            }
            out_info->race_id = enemy->meta_table[0][0];
            out_info->attr_id = enemy->meta_table[0][1];
            u8 *resist_ctx = enemy->resist_ctx;
            out_info->base_resist = G9EnemyResist_GetBase(resist_ctx);
            for (s32 elem_idx = 0; elem_idx < G9_ENEMY_ELEM_COUNT; elem_idx++)
                out_info->elem_resists[elem_idx] = G9EnemyResist_GetElem(resist_ctx, elem_idx);
            return 1;
        }
    }
    return 0;
}

#ifdef __cplusplus
}
#endif
