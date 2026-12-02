// FUN_02011b20 - readable. matched: src/arm9/FUN_02011b20.c
/* Return the first object in an intrusive list when obj is NULL, or the next object after obj. */
#include <psz_sdk_arm.h>

void *NNS_FndGetNextListObject(NnsFndList *intrusive_list, void *cur_obj)
{
    return !cur_obj
        ? intrusive_list->head
        : SDK_ARM_LIST_LINK_PTR(cur_obj, intrusive_list->link_offset)->next;
}
