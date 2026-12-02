// FUN_02077794 - readable. matched: src/arm9/FUN_02077794.c
/* Construct a three-slot quest objective list, initializing each embedded sub-object and clearing fields. */
#include <psz_game_v6.h>

G6QuestSlotList *QuestSlotList_Ctor(G6QuestSlotList *list)
{
    G6QuestSlotEntry *cursor = list->slots;
    s32 slot_idx;

    do {
        QuestSubObj_Ctor(cursor->sub_obj);
        cursor++;
    } while (cursor < &list->slots[G6_QUEST_SLOT_COUNT]);
    slot_idx = 0;
    list->active_count = 0;
    do {
        s32 val_idx;
        G6QuestSlotEntry *slot = &list->slots[slot_idx];

        slot->state_a = 0;
        slot->state_b = 0;
        slot->bit_flags &= ~7u;
        slot->bit_flags &= ~24u;
        slot->bit_flags &= ~96u;
        slot->id_a = -1;
        slot->id_b = -1;
        val_idx = 0;
        do {
            slot->values[val_idx] = 0;
            val_idx++;
        } while (val_idx < 2);
        QuestSubObj_Reset(slot->sub_obj);
        slot_idx++;
    } while (slot_idx < G6_QUEST_SLOT_COUNT);
    return list;
}
