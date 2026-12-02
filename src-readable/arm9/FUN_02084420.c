// FUN_02084420 - readable. matched: src/arm9/FUN_02084420.c
/* Check whether saving is forced or permitted by the active area descriptor, then start or clear it. */
#include <psz_gameplay_v5.h>

void QuestSave_CheckAndBegin(s32 force_save)
{
    u32 area_words[5];
    s32 area_kind;

    if (!force_save) {
        FieldGameState *game_state = g_FieldGameStateUnk;

        area_words[0] = game_state->area_desc_words[0];
        area_words[1] = game_state->area_desc_words[1];
        area_words[2] = game_state->area_desc_words[2];
        area_words[3] = game_state->area_desc_words[3];
        area_words[4] = game_state->area_desc_words[4];
        area_kind = -1;
        if (QuestSave_ParseSelection(area_words, &area_kind) && (area_kind == 0 || area_kind == 4))
            force_save = 1;
    }
    if (force_save)
        QuestSave_Begin();
    else
        g_QuestSaveState[1] = 0;
}
