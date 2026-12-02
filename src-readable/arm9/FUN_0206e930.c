// FUN_0206e930 - readable. matched: src/arm9/FUN_0206e930.c
/* Copy an enemy parameter entry (IDs 1..100) from the active database into an output record. */
#include <psz_gameplay_v5.h>

#pragma opt_propagation off

s32 EnemyParamDB_GetEntryById(void *unused_ctx, s32 enemy_id, EnemyParamOut *out_param)
{
    EnemyParamDatabase *db = g_EnemyParamDB;

    if (db && enemy_id >= ENEMY_PARAM_ID_MIN && enemy_id <= ENEMY_PARAM_ID_MAX) {
        EnemyParamRawEntry *raw_tbl = db->entries;
        s32 row_idx = enemy_id - 1;

        if (raw_tbl) {
            EnemyParamRawEntry *src_row = raw_tbl + row_idx;

            out_param->model_id = src_row->model_id;
            out_param->stats[0] = src_row->stats[0];
            out_param->stats[1] = src_row->stats[1];
            out_param->stats[2] = src_row->stats[2];
            out_param->stats[3] = src_row->stats[3];
            out_param->stats[4] = src_row->stats[4];
            out_param->stats[5] = src_row->stats[5];
            out_param->stats[6] = src_row->stats[6];
            out_param->stats[7] = src_row->stats[7];
            out_param->element_tag = src_row->element_tag;
            return 1;
        }
    }
    return 0;
}
