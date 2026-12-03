// FUN_02011a5c - readable. matched: src/arm9/FUN_02011a5c.c
/* Insert an object before target in an intrusive NNSFndList (or append when target is NULL). */
#include "psz_sdk_arm_v4.h"

void NNS_FndInsertListObject(NnsV4FndList *list, void *target, void *object)
{
    if (!target)
        NNS_V4_FndAppendListObject(list, object);
    else if (target == list->head_object)
        NNS_V4_FndPrependListObject(list, object);
    else {
        NnsV4FndLink *obj_link = NNS_V4_FND_OBJ_TO_LINK(list, object);
        void *prev_obj = NNS_V4_FND_OBJ_TO_LINK(list, target)->prev_object;
        NnsV4FndLink *prev_link = NNS_V4_FND_OBJ_TO_LINK(list, prev_obj);

        obj_link->prev_object = prev_obj;
        obj_link->next_object = target;
        prev_link->next_object = object;
        NNS_V4_FND_OBJ_TO_LINK(list, target)->prev_object = object;
        list->num_objects++;
    }
}
