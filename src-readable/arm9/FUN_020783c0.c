// FUN_020783c0 - readable. matched: src/arm9/FUN_020783c0.c
/* Copy all fields of a 16-byte QuestModeState structure and return the destination pointer. */
#include <psz_gameplay_v3.h>

QuestModeState *QuestModeState_Copy(QuestModeState *dst, QuestModeState *src)
{
    dst->mode_id = src->mode_id;
    dst->flags_a[0] = src->flags_a[0];
    dst->flags_a[1] = src->flags_a[1];
    dst->flags_a[2] = src->flags_a[2];
    dst->flags_a[3] = src->flags_a[3];
    dst->flags_a[4] = src->flags_a[4];
    dst->flags_a[5] = src->flags_a[5];
    dst->quest_id = src->quest_id;
    dst->flags_b[0] = src->flags_b[0];
    dst->flags_b[1] = src->flags_b[1];
    dst->flags_b[2] = src->flags_b[2];
    dst->flags_b[3] = src->flags_b[3];
    return dst;
}
