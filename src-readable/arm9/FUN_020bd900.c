// FUN_020bd900 - readable. matched: src/arm9/FUN_020bd900.c
/* Register matchmaking filter keys and token hashes with DWC and initiate a random Wi-Fi session search. */
#include "psz_game_v10.h"

int WifiMatch_StartRandomSearch(G10WifiMatchCtrl *ctrl, int param_a, int param_b, int param_c, int param_d)
{
    char filter_buf[G10_MATCH_FILTER_BUF_SIZE];
    int started = 0;

    if (ctrl->state == G10_MATCH_STATE_READY) {
        u64 token;
        ctrl->version_key = ctrl->region_code * 10 + G10_SELECT_BOOL(G10_WifiGetModeBit() == 1);
        G10_DwcAddMatchKeyInt(0, G10_MatchKeyVersion, &ctrl->version_key);
        G10_MatchParamsGlobal.param_a = param_a;
        G10_MatchParamsGlobal.param_b = param_b;
        G10_MatchParamsGlobal.param_c = param_c;
        G10_MatchParamsGlobal.param_d = param_d;
        G10_DwcAddMatchKeyInt(0, G10_MatchKeyParamsA, &G10_MatchParamsAddr);
        G10_DwcAddMatchKeyInt(0, G10_MatchKeyParamsB, &G10_MatchParamsExtra);
        token = G10_WifiGetSessionToken64();
        ctrl->token_hi = G10_AS_INT(token >> 32);
        ctrl->token_lo = G10_AS_INT(token & 0xffffffffULL);
        G10_DwcAddMatchKeyInt(0, G10_MatchKeyTokenHi, &ctrl->token_hi);
        G10_DwcAddMatchKeyInt(0, G10_MatchKeyTokenLo, &ctrl->token_lo);
        ctrl->token_hash = ctrl->hash_seed;
        ctrl->token_hash ^= ctrl->token_hi;
        ctrl->token_hash ^= ctrl->token_lo;
        G10_DwcAddMatchKeyInt(0, G10_MatchKeyTokenHash, &ctrl->token_hash);
        crt_snprintf(filter_buf, G10_MATCH_FILTER_MAX_LEN, G10_MatchFilterFmt, ctrl->version_key, G10_MatchParamsGlobal.param_a, G10_MatchParamsGlobal.param_b);
        started = G10_DwcConnectToAnybodyAsync(ctrl->max_players, filter_buf, G10_FN_PTR(G10_MatchOnComplete), 0, G10_FN_PTR(G10_MatchOnEvalPlayer), 0);
        if (started == 1)
            ctrl->state = G10_MATCH_STATE_SEARCHING;
    }
    return started;
}
