// FUN_020da7d4 - readable. matched: src/arm9/FUN_020da7d4.c
/* Free deferred dead servers and dispatch state-specific ServerBrowsing list thinking. */
#include "psz_upper_v5.h"

s32 SbServerList_Think(SbServerList *list)
{
    SbServerList_FreeDeadServers(list);
    switch (list->state) {
    case SB_LIST_STATE_RECEIVING:
    case SB_LIST_STATE_WAITING:
        return SbServerList_ThinkReceiving(list);
    case SB_LIST_STATE_IDLE:
        return SbServerList_ThinkIdle(list);
    case SB_LIST_STATE_CONNECTING:
    default:
        return 0;
    }
}
