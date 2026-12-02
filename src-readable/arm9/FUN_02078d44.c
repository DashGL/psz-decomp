// FUN_02078d44 - readable. matched: src/arm9/FUN_02078d44.c
/* Construct the embedded AreaCoord in a quest trigger coordinate and clear its flags. */
#include <psz_gameplay_v2.h>

QuestTriggerCoord *QuestTriggerCoord_Init(QuestTriggerCoord *coord_obj)
{
    Gp2_AreaCoordCtor(coord_obj);
    coord_obj->flags = 0;
    return coord_obj;
}
