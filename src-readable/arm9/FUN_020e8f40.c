// FUN_020e8f40 - readable. matched: src/arm9/FUN_020e8f40.c
/* Weighted-randomly promote one evaluated match host to the top score and re-sort the ServerBrowser list. */
#include "psz_upper_v9.h"

void DwcMatch_ShuffleEvalRank(void)
{
    u32 roll;
    s32 highest_score = 0;
    s32 weight_sum = 0;
    s32 idx;
    u32 cdf[DWC_MATCH_EVAL_MAX_SERVERS];

    if (Sb_BrowserCount(DwcMatch_GetControl()->server_browser) <= 1)
        return;
    for (idx = 0; idx < Sb_BrowserCount(DwcMatch_GetControl()->server_browser); idx++) {
        s32 score = Sb_ServerGetIntValue(Sb_BrowserGetServer(DwcMatch_GetControl()->server_browser, idx), g_DwcMatchEvalKeyStr, -1);
        if (score > highest_score)
            highest_score = score;
        weight_sum += g_DwcMatchEvalWeights[idx];
    }
    roll = Dwc_RandRange(DWC_MATCH_EVAL_PERCENT_SCALE);
    for (idx = 0; idx < Sb_BrowserCount(DwcMatch_GetControl()->server_browser); idx++) {
        if (idx == Sb_BrowserCount(DwcMatch_GetControl()->server_browser) - 1)
            break;
        cdf[idx] = (idx > 0 ? cdf[idx - 1] : 0) + (g_DwcMatchEvalWeights[idx] * DWC_MATCH_EVAL_PERCENT_SCALE) / weight_sum;
        if (roll < cdf[idx])
            break;
    }
    if (highest_score < DWC_MATCH_EVAL_MAX_SCORE)
        highest_score++;
    Sb_ServerSetIntValue(Sb_BrowserGetServer(DwcMatch_GetControl()->server_browser, idx), g_DwcMatchEvalKeyStr, highest_score);
    Sb_BrowserSort(DwcMatch_GetControl()->server_browser, 0, g_DwcMatchEvalKeyStr, 0);
}
