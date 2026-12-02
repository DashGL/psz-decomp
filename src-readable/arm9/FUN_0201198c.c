// FUN_0201198c - readable. matched: src/arm9/FUN_0201198c.c
/* Insert the first object into an empty NitroSystem intrusive doubly-linked list. */
#include <psz_sdk_arm.h>

void NNSi_FndSetFirstObject(NnsFndListVol *intrusive_list, void *first_obj)
{
    NnsFndLink *obj_link = SDK_ARM_LIST_LINK_PTR(first_obj, intrusive_list->link_offset);

    obj_link->next = 0;
    obj_link->prev = 0;
    intrusive_list->head = first_obj;
    intrusive_list->tail = first_obj;
    intrusive_list->num_objects += 1;
}
