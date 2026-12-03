// FUN_02011a0c - readable. matched: src/arm9/FUN_02011a0c.c
/* Prepend an object to the head of an intrusive NitroSystem doubly-linked list. */
#include <psz_sdk_arm_v2.h>

void NNS_FndPrependListObject(NnsV2FndList *target_list, void *obj)
{
    u32 link_ofs;
    void *prev_head;

    if (!target_list->head) {
        NNSi_FndSetFirstObject(target_list, obj);
        return;
    }
    link_ofs = target_list->link_offset;
    NNS_V2_LIST_LINK(obj, link_ofs)->prev = 0;
    prev_head = target_list->head;
    NNS_V2_LIST_LINK(obj, link_ofs)->next = prev_head;
    link_ofs = target_list->link_offset;
    prev_head = target_list->head;
    NNS_V2_LIST_LINK(prev_head, link_ofs)->prev = obj;
    target_list->head = obj;
    target_list->num_objects++;
}
