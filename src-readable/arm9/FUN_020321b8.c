// FUN_020321b8 - readable. matched: src/arm9/FUN_020321b8.c
/* Look up the message bank section index for (col, row) from the multi or solo LUT. */
#include <psz_scene.h>

extern u8 g_GameConfig[];
extern const int g_QuestMsgTableMulti[QUEST_MSG_ROW_MAX][QUEST_MSG_COL_MAX];
extern const int g_QuestMsgTableSolo[QUEST_MSG_ROW_MAX][QUEST_MSG_COL_MAX];

int QuestManager_GetMsgBankIndex(QuestManager *mgr, int col, int row)
{
    if (row >= 0 && row < QUEST_MSG_ROW_MAX && col >= 0 && col < QUEST_MSG_COL_MAX) {
        if (GameConfig_IsMultiplayer(g_GameConfig))
            return g_QuestMsgTableMulti[row][col];
        return g_QuestMsgTableSolo[row][col];
    }
    return -1;
}
