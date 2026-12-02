// FUN_020a7844 - readable. matched: src/arm9/FUN_020a7844.c
/* Validate an item drop record and roll a random element attribute tier (0, 3, 6, or 9). */
#include <psz_hud_sys.h>

int ItemDrop_RollElementAttr(ItemDropRecord *drop_rec)
{
    ItemDropKey key_check;
    ItemDropKey key_kind;
    int applied = 0;
    int eligible = 0;

    key_check = drop_rec->key;
    if (ItemId_IsValid(&key_check, 0)) {
        key_kind = drop_rec->key;
        if (ItemId_MatchesCategory(&key_kind, ITEM_ROLL_SPECIAL_KIND))
            eligible = 1;
    }
    if (eligible) {
        int rolled_tier = StageRng_RandRange(ITEM_ROLL_ATTR_COUNT) * ITEM_ROLL_ATTR_STEP;
        s32 prev_word = drop_rec->attr_word;
        applied = 1;
        drop_rec->attr_word = ((prev_word & ~ITEM_ROLL_ATTR_MASK) | (rolled_tier << ITEM_ROLL_ATTR_SHIFT)) & ~ITEM_ROLL_SUB_CLEAR_MASK;
    }
    return applied;
}
