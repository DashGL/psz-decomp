// FUN_02011b38 - readable. matched: src/arm9/FUN_02011b38.c
/* Return the last object in an intrusive list when obj is NULL, or the previous object before obj. */
#include <psz_sdk_arm.h>

void *NNS_FndGetPrevListObject(NnsFndList *intrusive_list, void *cur_obj)
{
    return !cur_obj
        ? intrusive_list->tail
        : SDK_ARM_LIST_LINK_PTR(cur_obj, intrusive_list->link_offset)->prev;
}
