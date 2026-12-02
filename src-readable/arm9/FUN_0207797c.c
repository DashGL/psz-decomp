// FUN_0207797c - readable. matched: src/arm9/FUN_0207797c.c
/* Forward a quest objective copy to the raw 36-byte quest objective record copier. */
#include <psz_gameplay_v2.h>

void QuestObjective_Copy(QuestObjRecord *dst_rec, const QuestObjRecord *src_rec)
{
    QuestObjective_CopyRaw(dst_rec, src_rec);
}
