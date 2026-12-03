// FUN_020c0cc0 - readable. matched: src/arm9/FUN_020c0cc0.c
/* Validate a text friend code against the 64-slot friend list, optionally committing it into the first free slot. */
#include "psz_game_v10.h"

int FriendList_RegisterByText(const char *code_text, int commit)
{
    u64 friend_code;
    u64 own_code;
    G10FriendKey12 token;
    int free_slot, idx;

    G10_FriendPrepareUserData();
    friend_code = G10_DwcStringToFriendKey(code_text);
    if (G10_DwcCheckFriendKey(G10_DwcUserData, G10_AS_U32(friend_code), G10_AS_U32(friend_code >> 32)) == 1) {
        own_code = G10_DwcGetOwnFriendKey(G10_DwcUserData);
        if (friend_code && friend_code == own_code)
            return G10_FRIEND_ERR_OWN_KEY;
        G10_FriendLockList();
        free_slot = -1;
        for (idx = 0; idx < G10_FRIEND_LIST_CAP; idx++) {
            if (G10_DwcIsValidFriendData(&G10_FriendKeyTable[idx]) == 1) {
                if (G10_DwcGetFriendKeyFromData(&G10_FriendKeyTable[idx]) == friend_code)
                    return G10_FRIEND_ERR_DUPLICATE;
            } else if (free_slot == -1)
                free_slot = idx;
        }
        if (free_slot == -1)
            return G10_FRIEND_ERR_FULL;
        if (commit == 1) {
            G10_DwcCreateFriendKeyToken(&token, G10_AS_U32(friend_code), G10_AS_U32(friend_code >> 32));
            G10_FriendKeyTable[free_slot] = token;
            G10_FriendInitEntryByCode(&G10_FriendMetaTable[free_slot], G10_AS_U32(friend_code), G10_AS_U32(friend_code >> 32));
            G10_FriendCommitList();
        }
        return free_slot;
    }
    return G10_FRIEND_ERR_INVALID;
}
