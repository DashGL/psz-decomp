// FUN_020e2db0 - readable. matched: src/arm9/FUN_020e2db0.c
/* Zero a friend list slot and notify the registered friend-deleted callback. */
#include "psz_upper_v4.h"

void DwcFriend_DeleteEntryAndNotify(DwcFriendData *friend_list, s32 index, s32 reason)
{
    if (g_DwcFriendGlobalsAlt.ctrl) {
        DwcFriendWork *work;
        void (*delete_cb)(s32, s32, void *);
        MI_CpuFill8(&friend_list[index], 0, DWC_FRIEND_RECORD_BYTES);
        work = g_DwcFriendGlobalsAlt.ctrl;
        delete_cb = work->delete_cb;
        if (delete_cb)
            delete_cb(index, reason, work->delete_param);
    }
}
