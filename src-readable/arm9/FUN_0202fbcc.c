// FUN_0202fbcc - readable. matched: src/arm9/FUN_0202fbcc.c
/* Return the head node of the WCM discovered AP linked list if the list buffer is valid. */
#include <psz_nns_arm_v2.h>

WcmApListNode *WCMi_GetApListHead(void)
{
    WcmWork *work = WCMi_GetSystemWork();
    WcmApListHeader *hdr = work->ap_list_buf;

    if (hdr && NNS2_U32(work->ap_list_size) > WCM_APLIST_HEADER_BYTES)
        return hdr->head;
    return 0;
}
