// FUN_020328d8 - readable. matched: src/arm9/FUN_020328d8.c
/* Initialize a QuestEventRecord with empty coordinate, zero flags, and invalid ID. */
#include <psz_scene.h>

QuestEventRecord *QuestEventRecord_Init(QuestEventRecord *rec)
{
    AreaCoord_Ctor(&rec->coord);
    rec->flags = 0;
    rec->event_id = AREA_ID_INVALID;
    return rec;
}
