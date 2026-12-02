// FUN_02043680 - readable. matched: src/arm9/FUN_02043680.c
/* Initialize a 59-word combat damage context to sentinel IDs, zeroed accumulators, and unit scales. */
#include <psz_stage_v4.h>

void CombatDamageCtx_ResetDefaults(CombatDamageCtxV4 *ctx)
{
    s32 idx;
    ctx->words[0] = STAGE_V4_SENTINEL_NONE;
    ctx->words[1] = STAGE_V4_SENTINEL_NONE;
    ctx->words[2] = STAGE_V4_SENTINEL_NONE;
    for (idx = 0; idx < 4; idx++)
        ctx->words[3 + idx] = 0;
    ctx->words[7] = STAGE_V4_SENTINEL_NONE;
    ctx->words[8] = 2;
    ctx->words[9] = 0;
    ctx->words[10] = 0;
    ctx->words[11] = 0;
    ctx->words[12] = 0;
    ctx->words[13] = 0;
    ctx->words[14] = 0;
    ctx->words[15] = STAGE_V4_SENTINEL_NONE;
    ctx->words[16] = 0;
    ctx->words[17] = 0;
    ctx->words[18] = 0;
    ctx->words[19] = 0;
    for (idx = 0; idx < 2; idx++) {
        ctx->words[20 + 4 * idx] = 0;
        ctx->words[21 + 4 * idx] = 0;
        ctx->words[22 + 4 * idx] = 0;
        ctx->words[23 + 4 * idx] = 0;
    }
    ctx->words[28] = STAGE_V4_SENTINEL_NONE;
    ctx->words[29] = 0;
    ctx->words[30] = 0;
    ctx->words[31] = 0;
    ctx->words[32] = STAGE_V4_SENTINEL_NONE;
    ctx->words[33] = 0;
    ctx->words[34] = 0;
    ctx->words[35] = 0;
    ctx->words[36] = 0;
    ctx->words[37] = 0;
    ctx->words[38] = 0;
    ctx->words[39] = 0;
    ctx->words[40] = 0;
    ctx->words[41] = 0;
    ctx->words[42] = 0;
    ctx->words[43] = 0;
    ctx->words[44] = 0;
    ctx->words[45] = 0;
    ctx->words[46] = 0;
    ctx->words[47] = 0;
    ctx->words[48] = 0;
    ctx->words[49] = FX32_ONE;
    ctx->words[50] = FX32_ONE;
    ctx->words[51] = 0;
    ctx->words[52] = 0;
    ctx->words[53] = 0;
    ctx->words[54] = FX32_ONE;
    ctx->words[55] = 0;
    ctx->words[56] = 0;
    ctx->words[57] = 0;
    ctx->words[58] = 0;
}
