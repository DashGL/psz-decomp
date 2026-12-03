// FUN_0204ead0 - readable. matched: src/arm9/FUN_0204ead0.c
/* Look up an item/reward record by type (0..10) and value, and dispatch non-empty records to the matching handler. */
#include "psz_game_v9.h"

#ifdef __cplusplus
extern "C" {
#endif

s32 RewardItem_DispatchToActor(s32 actor_id, s32 reward_type, s32 entry_val)
{
    G9RewardItemRec record;
    G9ItemKey4 key_copy;
    s32 dispatched = 0;
    s32 route_a = 0;
    s32 route_b = 0;
    s32 route_c = 0;
    s32 word_idx;
    u32 word_sum;
    G9ItemRec_Normalize(&record);
    switch (reward_type) {
    case 0:
    case 1:
    case 2:
        record = G9Reward_LookupRecord(reward_type, entry_val);
        break;
    case 3:
    case 4:
    case 5:
        record = G9Reward_LookupRecord(reward_type, entry_val);
        break;
    case 6:
    case 7:
    case 8:
        record = G9Reward_LookupRecord(reward_type, entry_val);
        route_a = 1;
        break;
    case 10:
        record = G9Reward_LookupRecord(reward_type, entry_val);
        route_b = 1;
        break;
    case 9:
        record = G9Reward_LookupRecord(reward_type, entry_val);
        route_c = 1;
        break;
    }
    word_sum = 0;
    for (word_idx = 0; word_idx < 3; word_idx++)
        word_sum += record.words[word_idx];
    key_copy = record.key;
    {
        u32 key_word = (G9_AS_U32(key_copy.bytes[0]) << 24)
                       | (G9_AS_U32(key_copy.bytes[1]) << 16)
                       | (G9_AS_U32(key_copy.bytes[2]) << 8)
                       | G9_AS_U32(key_copy.bytes[3]);
        s32 is_ff = !!(key_word == G9_ITEM_KEY_EMPTY_U32);
        s32 is_empty = !!(is_ff && word_sum == 0);
        if (!is_empty) {
            if (route_a)
                G9Reward_DispatchTypeA(actor_id, &record);
            else if (route_b)
                G9Reward_DispatchTypeB(actor_id, &record);
            else if (route_c)
                G9Reward_DispatchTypeC(actor_id, &record);
            else
                G9Reward_DispatchDefault(actor_id, &record);
            dispatched = 1;
        }
    }
    return dispatched;
}

#ifdef __cplusplus
}
#endif
