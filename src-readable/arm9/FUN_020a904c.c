// FUN_020a904c - readable. matched: src/arm9/FUN_020a904c.c
/* Construct a status bonus table with unit fixed-point scale and six zeroed primary and secondary slots. */
#include <psz_ui_v5.h>

StatusBonusTable *StatusBonusTable_Ctor(StatusBonusTable *table)
{
    s32 slot_idx;

    table->vtable = g_StatusBonusVtable;
    table->base_scale = 0;
    Ui_MemZero(table->bonus_a, STATUS_BONUS_ARRAY_BYTES);
    Ui_MemZero(table->bonus_b, STATUS_BONUS_ARRAY_BYTES);
    table->base_scale = STATUS_BONUS_SCALE_ONE;
    for (slot_idx = 0; slot_idx < STATUS_BONUS_SLOT_COUNT; slot_idx++) {
        table->bonus_a[slot_idx] = 0;
        table->bonus_b[slot_idx] = 0;
    }
    return table;
}
