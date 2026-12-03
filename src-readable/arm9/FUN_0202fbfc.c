// FUN_0202fbfc - readable. matched: src/arm9/FUN_0202fbfc.c
/* Search the WCM discovered AP linked list for an entry matching the given 6-byte BSSID. */
#include <psz_nns_arm_v2.h>

WcmApListNode *WCMi_FindApListByBssid(void *bssid)
{
    WcmWork *work = WCMi_GetSystemWork();
    WcmApListNode *cur = 0;
    WcmApListHeader *hdr = work->ap_list_buf;

    if (!bssid)
        return 0;
    if (hdr && NNS2_U32(work->ap_list_size) > WCM_APLIST_HEADER_BYTES) {
        for (cur = hdr->head; cur; cur = cur->next) {
            if (WCMi_CompareBssid(cur->bssid, bssid))
                break;
        }
    }
    return cur;
}
