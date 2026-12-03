// FUN_020119b8 - readable. matched: src/arm9/FUN_020119b8.c
/* Append an object to the tail of an intrusive NitroSystem doubly-linked list. */
#include <psz_sdk_arm_v2.h>

void NNS_FndAppendListObject(NnsV2FndList *target_list, void *obj)
{
    u16 link_ofs;

    if (!target_list->head) {
        NNSi_FndSetFirstObject(target_list, obj);
        return;
    }
    link_ofs = target_list->link_offset;
    NNS_V2_LIST_LINK(obj, link_ofs)->prev = target_list->tail;
    NNS_V2_LIST_LINK(obj, link_ofs)->next = 0;
    NNS_V2_LIST_LINK(target_list->tail, target_list->link_offset)->next = obj;
    NNS_V2_VOL_U32(target_list->tail) = NNS_V2_U32(obj);
    NNS_V2_VOL_U16(target_list->num_objects)++;
}
