// FUN_020719d8 - readable. matched: src/arm9/FUN_020719d8.c
/* Allocate a damage popup slot from the 20-entry pool, reusing a matching/free slot or evicting the oldest. */
#include <psz_game_v6.h>

s32 DamagePopup_AllocateSlot(G6DamagePopupEntry *pool, G6DamagePopupEntry *incoming)
{
    s32 slot_idx;
    s32 oldest_idx;
    s32 min_timer;

    if (incoming) {
        if (incoming->value > G6_DAMAGE_POPUP_MAX_VAL || incoming->value < 0)
            return -1;
        if (incoming->type == 8 || incoming->type == 6)
            incoming->timer = G6_DAMAGE_POPUP_LONG_TIMER;
        if (incoming->type == -1)
            return 0;
        if (incoming->type == 10) {
            for (slot_idx = 0; slot_idx < G6_DAMAGE_POPUP_SLOTS; slot_idx++) {
                if (pool[slot_idx].type == 10) {
                    DamagePopup_CopySlot(&pool[slot_idx], incoming);
                    return slot_idx;
                }
            }
        }
        for (slot_idx = 0; slot_idx < G6_DAMAGE_POPUP_SLOTS; slot_idx++) {
            if (pool[slot_idx].type == -1) {
                DamagePopup_CopySlot(&pool[slot_idx], incoming);
                return slot_idx;
            }
        }
        oldest_idx = 0;
        min_timer = G6_DAMAGE_POPUP_DEFAULT_TIMER;
        for (slot_idx = 1; slot_idx < G6_DAMAGE_POPUP_SLOTS; slot_idx++) {
            if (pool[slot_idx].timer < min_timer) {
                min_timer = pool[slot_idx].timer;
                oldest_idx = slot_idx;
            }
        }
        pool[oldest_idx].type = G6_VOL_LOAD_TYPE(incoming);
        pool[oldest_idx].pos = incoming->pos;
        pool[oldest_idx].value = incoming->value;
        pool[oldest_idx].timer = incoming->timer;
        pool[oldest_idx].offset_x = incoming->offset_x;
        pool[oldest_idx].offset_y = incoming->offset_y;
        pool[oldest_idx].style = incoming->style;
        pool[oldest_idx].timer = G6_DAMAGE_POPUP_DEFAULT_TIMER;
        return oldest_idx;
    }
    return -1;
}
