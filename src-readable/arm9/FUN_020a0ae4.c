// FUN_020a0ae4 - readable. matched: src/arm9/FUN_020a0ae4.c
/* Load the message banks for a tips category (0..8), allocate its card index deck, and shuffle via LCG. */
#include <psz_ui_v6.h>

void StageTipsDeck_LoadAndShuffle(StageTipsDeck *deck, s32 category)
{
    void *msg_mgr;
    s32 card_count;
    s32 card_idx;

    if (category <= -1 || category >= STAGE_TIPS_CAT_COUNT)
        return;
    deck->category_id = category;
    msg_mgr = UiV6_MsgMgrGetInstance();
    if (!msg_mgr)
        return;
    deck->cat_msg_table = UiV6_MsgMgrLoadBank(msg_mgr, g_TipsCategoryPaths[deck->category_id], STAGE_TIPS_MSG_BANK_A);
    deck->common_msg_table = UiV6_MsgMgrLoadBank(msg_mgr, g_TipsCommonPath, STAGE_TIPS_MSG_BANK_B);
    if (deck->order_array)
        return;
    card_count = g_TipsCategoryCounts[deck->category_id];
    deck->order_array = UiV6_AllocArrayRaw(card_count << 2);
    if (!deck->order_array)
        return;
    for (card_idx = 0; card_idx < card_count; card_idx++)
        deck->order_array[card_idx] = card_idx;
    for (card_idx = 0; card_idx < card_count; card_idx++) {
        u64 swap_idx;
        s32 *order_ptr;
        s32 prev_val;

        g_TipsShuffleLcg[0] = g_TipsShuffleLcg[1] * g_TipsShuffleLcg[0] + g_TipsShuffleLcg[2];
        swap_idx = g_TipsShuffleLcg[0] >> 32;
        if (card_count)
            swap_idx = (swap_idx * UIV6_TO_U32(card_count)) >> 32;
        order_ptr = deck->order_array;
        prev_val = order_ptr[card_idx];
        order_ptr[card_idx] = order_ptr[UIV6_TO_U32(swap_idx)];
        deck->order_array[UIV6_TO_U32(swap_idx)] = prev_val;
    }
}
