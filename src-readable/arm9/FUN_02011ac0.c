// FUN_02011ac0 - readable. matched: src/arm9/FUN_02011ac0.c
/* Unlink an object from an intrusive NitroSystem doubly-linked list and decrement its count. */
#include <psz_sdk_arm_v2.h>

void NNS_FndRemoveListObject(NnsV2FndList *target_list, void *obj)
{
    u32 link_ofs = target_list->link_offset;
    void **entry_link = NNS_V2_LIST_LINK_RAW(obj, link_ofs);
    void *prev_obj = entry_link[0];
    void *next_obj;

    if (!prev_obj)
        target_list->head = entry_link[1];
    else
        NNS_V2_LIST_LINK(prev_obj, link_ofs)->next = entry_link[1];
    next_obj = entry_link[1];
    if (!next_obj)
        target_list->tail = entry_link[0];
    else
        NNS_V2_LIST_LINK(next_obj, target_list->link_offset)->prev = entry_link[0];
    entry_link[0] = 0;
    entry_link[1] = 0;
    target_list->num_objects--;
}
