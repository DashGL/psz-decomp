// FUN_020bdf28 - readable. matched: src/arm9/FUN_020bdf28.c
/* Poll the 64 Wi-Fi friend status slots for the highest-priority pending notification and copy its payload out. */
#include "psz_game_v10.h"

int WifiFriend_PollPendingNotice(G10WifiNoticeMgr *mgr, int *out_slot, void *out_profile)
{
    int selected = -1;
    int idx;
    G10FriendNoticeSlot *slot;

    for (idx = 0; idx < G10_WIFI_NOTICE_SLOTS; idx++) {
        slot = &mgr->slots[idx];
        if (!slot->notified && slot->notice_kind == G10_WIFI_NOTICE_PRIO_HIGH) {
            selected = idx;
            break;
        }
    }
    if (selected == -1) {
        for (idx = 0; idx < G10_WIFI_NOTICE_SLOTS; idx++) {
            G10FriendKey12 *keys;
            G10FriendProfileTemp temp;
            int aux;
            slot = &mgr->slots[idx];
            if (slot->notified || slot->ready_flag != 1 || slot->notice_kind != G10_WIFI_NOTICE_PRIO_LOW)
                continue;
            if (!G10_FriendProfileIsEmpty(&slot->profile_b0)) {
                selected = idx;
                break;
            }
            keys = G10_FriendGetKeyArray();
            if (!keys)
                continue;
            G10_FriendProfileInitTemp(&temp);
            MI_CpuFill8(&temp, 0, sizeof(G10FriendProfileTemp));
            aux = 0;
            G10_DwcGetFriendStatusData(&keys[idx], &temp, &aux);
            if (G10_FriendProfileIsEmpty(&temp))
                break;
            slot = &mgr->slots[idx];
            slot->profile_b0 = temp.b0;
            slot->profile_b1 = temp.b1;
            slot->words = temp.words;
            selected = idx;
            break;
        }
    }
    if (selected != -1) {
        slot = &mgr->slots[selected];
        if (!(mgr->debounce_timer && mgr->last_slot == selected && mgr->last_kind == slot->notice_kind)) {
            mgr->last_slot = selected;
            mgr->last_kind = slot->notice_kind;
            mgr->debounce_timer = G10_WIFI_NOTICE_DEBOUNCE_FRAMES;
            slot->notified = 1;
            *out_slot = selected;
            G10_WifiNoticeCopyOut(out_profile, &slot->profile_b0);
            return slot->notice_kind;
        }
    }
    return 0;
}
