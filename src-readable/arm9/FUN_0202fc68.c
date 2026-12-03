// FUN_0202fc68 - readable. matched: src/arm9/FUN_0202fc68.c
/* Search the WCM discovered AP linked list for the node carrying the requested index. */
#include <psz_nns_arm_v2.h>

WcmApListNode *WCMi_FindApListByIndex(s32 index)
{
    WcmWork *work = WCMi_GetSystemWork();
    WcmApListHeader *hdr = work->ap_list_buf;
    WcmApListNode *cur = 0;

    if (hdr && NNS2_U32(work->ap_list_size) > WCM_APLIST_HEADER_BYTES) {
        cur = hdr->head;
        if (cur) {
            do {
                if (cur->index == index)
                    break;
                cur = cur->next;
            } while (cur);
        }
    }
    return cur;
}
