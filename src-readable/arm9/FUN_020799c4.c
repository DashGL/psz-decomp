// FUN_020799c4 - readable. matched: src/arm9/FUN_020799c4.c
/* Copy a 3D position into the quest marker object and mark the marker active. */
#include <psz_gameplay_v2.h>

void QuestMarkerObj_SetPos(QuestMarkerObj *marker, const VecFx32 *new_pos)
{
    marker->pos = *new_pos;
    marker->active = 1;
}
