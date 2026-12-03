// FUN_020bdbb0 - readable. matched: src/arm9/FUN_020bdbb0.c
/* Evaluate a DWC matchmaking server entry by validating friend key, seed parity, and blocklist. */
#include "psz_upper_v7.h"

s32 WifiMatch_EvalServerEntry(UpperWifiMatchMgr *mgr, void *server_entry)
{
    UpperWifiMatchMgr *mgr_local = mgr;
    void *srv_local = server_entry;
    s32 eval_score = 0;
    s32 key_hi = DwcMatch_GetServerIntKey(srv_local, g_DwcKeyFriendHi, eval_score);
    s32 key_lo = DwcMatch_GetServerIntKey(srv_local, g_DwcKeyFriendLo, 0);
    s64 friend_key = UPPER7_PACK_S64(key_hi, key_lo);
    void *user_data = FriendMgr_GetDwcUserData(FriendMgr_GetInstance());
    if (user_data && !Dwc_CheckFriendKeyValid(user_data, friend_key))
        friend_key = 0;
    if (friend_key) {
        s32 rnd_key = DwcMatch_GetServerIntKey(srv_local, g_DwcKeyPszRnd, 0);
        if (((rnd_key ^ key_hi) ^ key_lo) > 0) {
            s32 srv_rem = ((rnd_key ^ key_hi) ^ key_lo) % UPPER_WIFI_EVAL_MOD;
            s32 own_seed = mgr_local->match_seed;
            s32 own_rem = own_seed % UPPER_WIFI_EVAL_MOD;
            if ((own_rem == 0 && srv_rem) || (own_rem && srv_rem == 0))
                friend_key = 0;
        } else
            friend_key = 0;
    }
    if (friend_key) {
        if (FriendMgr_IsKeyBlocked(friend_key) == 1)
            eval_score = 0;
        else
            eval_score = UPPER_WIFI_EVAL_SCORE_OK;
    }
    return eval_score;
}
