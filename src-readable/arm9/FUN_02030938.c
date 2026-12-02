// FUN_02030938 - readable. matched: src/arm9/FUN_02030938.c
/* Validate an area flag lookup key and return the cell pointer, or a zeroed fallback byte on error. */
#include <psz_stage_col.h>

u8 *AreaFlagTable_LookupCell(AreaFlagTable *flag_table, const AreaFlagKey *key)
{
    int is_invalid = 0;
    u8 *table_base = flag_table->base;
    int room_idx;
    u32 col_idx;

    if (!table_base)
        is_invalid = 1;
    if (flag_table->check_kind) {
        int expected_kind = flag_table->kind;
        if (expected_kind < 0 || key->kind != expected_kind)
            is_invalid = 1;
    }
    room_idx = key->room_idx;
    if (room_idx < 0 || room_idx >= flag_table->count)
        is_invalid = 1;
    col_idx = key->column;
    if (col_idx >= AREA_FLAG_COL_COUNT)
        is_invalid = 1;
    if (is_invalid) {
        g_AreaFlagFallback[0] = 0;
        return g_AreaFlagFallbackAlias;
    }
    return table_base + (col_idx + AREA_FLAG_COL_COUNT * room_idx);
}
