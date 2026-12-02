// FUN_02077984 - readable. matched: src/arm9/FUN_02077984.c
/* Copy a 36-byte quest objective record (2 header bytes, 6 words, and an 8-byte tail block). */
#include <psz_gameplay_v2.h>

void QuestObjective_CopyRaw(QuestObjRecord *dst_rec, const QuestObjRecord *src_rec)
{
    dst_rec->byte_a = src_rec->byte_a;
    dst_rec->byte_b = src_rec->byte_b;
    dst_rec->word_a = src_rec->word_a;
    dst_rec->word_b = src_rec->word_b;
    dst_rec->word_c = src_rec->word_c;
    dst_rec->word_d = src_rec->word_d;
    dst_rec->word_e = src_rec->word_e;
    dst_rec->word_f = src_rec->word_f;
    dst_rec->tail = src_rec->tail;
}
