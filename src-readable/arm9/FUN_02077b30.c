// FUN_02077b30 - readable. matched: src/arm9/FUN_02077b30.c
/* Copy a quest objective record from source into destination (source-first argument order). */
#include <psz_gameplay_v2.h>

void QuestObjective_CopyTo(const QuestObjRecord *src_rec, QuestObjRecord *dst_rec)
{
    QuestObjective_CopyRaw(dst_rec, src_rec);
}
