// FUN_020c0da8 - readable. matched: src/arm9/FUN_020c0da8.c
/* Register or update a DWC friend token in the 64-slot friend table, writing the matched or newly assigned slot index. */
#include "psz_game_v10.h"

int FriendList_RegisterByToken(const G10FriendKey12 *identity, u64 friend_code, const void *name, const void *extra, int *out_slot)
{
    G10FriendKey12 own_token;
    int free_slot;
    int idx;

    if (G10_DwcIsValidFriendData(identity) == 1) {
        G10_FriendPrepareUserData();
        G10_DwcCreateExchangeToken(G10_DwcUserData, &own_token);
        if (G10_DwcIsEqualFriendData(identity, &own_token) == 1)
            return G10_FRIEND_ERR_OWN_KEY;
        if (G10_DwcCountValidFriends(G10_FriendKeyTable, G10_FRIEND_LIST_CAP) == G10_FRIEND_LIST_CAP && !G10_FriendHasEvictableSlot())
            return G10_FRIEND_ERR_FULL;
        G10_FriendLockList();
        free_slot = -1;
        for (idx = 0; idx < G10_FRIEND_LIST_CAP; idx++) {
            if (G10_DwcIsValidFriendData(&G10_FriendKeyTable[idx]) == 1) {
                if (G10_DwcIsEqualFriendData(identity, &G10_FriendKeyTable[idx]) == 1) {
                    G10FriendEntry52 *meta = &G10_FriendMetaTable[idx];
                    if (!meta->friend_code && friend_code)
                        meta->friend_code = friend_code;
                    G10_FriendUpdateEntryExtra(meta, extra);
                    G10_FriendCommitList();
                    *out_slot = idx;
                    return G10_FRIEND_ERR_DUPLICATE;
                }
            } else if (free_slot == -1)
                free_slot = idx;
        }
        if (free_slot == -1)
            return G10_FRIEND_ERR_FULL;
        G10_FriendKeyTable[free_slot] = *identity;
        G10_FriendInitEntryFull(&G10_FriendMetaTable[free_slot], friend_code, name, extra);
        G10_FriendCommitList();
        *out_slot = free_slot;
        return free_slot;
    }
    return G10_FRIEND_ERR_INVALID;
}
