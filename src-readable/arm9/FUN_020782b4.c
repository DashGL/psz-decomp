// FUN_020782b4 - readable. matched: src/arm9/FUN_020782b4.c
/* Consume a pending quest result into the destination record and clear the pending flag. */
#include <psz_gameplay_v4.h>

s32 QuestResult_ConsumePending(QuestResultRecord *out_rec)
{
    if (g_QuestResultState.flags & QUEST_RESULT_FLAG_PENDING) {
        QuestResultRecord_Copy(out_rec, &g_QuestResultPendingRec);
        out_rec->value = g_QuestResultState.value;
        g_QuestResultState.flags &= ~QUEST_RESULT_FLAG_PENDING;
        return 1;
    }
    return 0;
}
