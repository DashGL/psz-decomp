// FUN_02027f48 - readable. matched: src/arm9/FUN_02027f48.c
/* Search an intrusive singly-linked socket list and return the pointer-to-link slot for target. */
#include <psz_nns_arm_v2.h>

SoclSocket **SOCLi_SocketFindInList(SoclSocket **list_head, SoclSocket *target)
{
    SoclSocket *cur = *list_head;

    while (cur) {
        if (cur == target)
            return list_head;
        list_head = &cur->next;
        cur = *list_head;
    }
    return 0;
}
