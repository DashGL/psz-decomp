// FUN_02043780 - readable. matched: src/arm9/FUN_02043780.c
/* Initialize a 29-word combat hit context to sentinel handles, zeroed counters, and unit scale. */
#include <psz_stage_v4.h>

void CombatHitCtx_ResetDefaults(CombatHitCtxV4 *ctx)
{
    s32 idx;
    ctx->words[0] = STAGE_V4_HANDLE_NONE;
    ctx->words[1] = 0;
    ctx->words[2] = 0;
    ctx->words[3] = 0;
    ctx->words[4] = 0;
    ctx->words[5] = 0;
    for (idx = 0; idx < 5; idx++)
        ctx->words[6 + idx] = 0;
    ctx->words[11] = FX32_ONE;
    ctx->words[12] = 0;
    ctx->words[13] = 0;
    ctx->words[14] = 0;
    ctx->words[15] = 0;
    ctx->words[16] = 0;
    ctx->words[17] = 0;
    ctx->words[18] = 0;
    ctx->words[19] = 0;
    ctx->words[20] = 0;
    ctx->words[21] = 0;
    ctx->words[22] = STAGE_V4_HANDLE_NONE;
    ctx->words[23] = 0;
    ctx->words[24] = 0;
    ctx->words[25] = 0;
    ctx->words[26] = 0;
    ctx->words[27] = STAGE_V4_HANDLE_NONE;
    ctx->words[28] = 0;
}
