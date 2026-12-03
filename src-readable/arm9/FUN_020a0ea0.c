// FUN_020a0ea0 - readable. matched: src/arm9/FUN_020a0ea0.c
/* Sync quest-clear flags, multiplayer title bit, and area clear records into the player's save statistics block. */
#include "psz_game_v8.h"

#pragma opt_strength_reduction off

void SaveStats_SyncQuestClear(void)
{
    s32 state_copy[5];
    int quest_id;
    u8 mult_a = 0;
    u8 mult_b;
    G8StageSessionInfo *session;
    g_G8AchievementPending = 0;
    if (g_G8FieldObj76)
        mult_a = g_G8FieldObj76->multiplier;
    if (g_G8FieldObj45)
        mult_b = g_G8FieldObj45->factor;
    else
        mult_b = 0;
    if (g_G8FieldObj04)
        g_G8FieldObj04->product = G8_AS_U8(mult_a * mult_b);
    G8SaveStats_ResetCounters();
    if (G8NetMode_IsMultiplayer(g_G8NetModeState) && G8Party_GetMemberCount() >= 2)
        G8_SAVE_TITLE_SUB(G8SaveMgr_GetStats(G8ActionMgr_Get()))->title_flags |= 0x80;
    session = g_G8StageSessionInfo;
    state_copy[0] = session->state_words[0];
    state_copy[1] = session->state_words[1];
    state_copy[2] = session->state_words[2];
    state_copy[3] = session->state_words[3];
    state_copy[4] = session->state_words[4];
    quest_id = -1;
    if (G8Session_GetQuestClearId(state_copy, &quest_id)) {
        int clear_idx;
        for (clear_idx = 0; clear_idx < 6; clear_idx++) {
            if (quest_id == g_G8QuestClearIds[clear_idx]) {
                G8_SAVE_TITLE_SUB(G8SaveMgr_GetStats(G8ActionMgr_Get()))->clear_mask |= 1 << clear_idx;
                break;
            }
        }
    }
    if (state_copy[0] == 8)
        G8SaveStats_RecordAreaClear(g_G8StageSessionInfo->area_id - 1, g_G8DifficultyTable[0x0d]);
}
