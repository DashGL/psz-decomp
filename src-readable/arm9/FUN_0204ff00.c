// FUN_0204ff00 - readable. matched: src/arm9/FUN_0204ff00.c
/* Store four Mag effect parameters, clear the captured target word, and bind on-hit/on-end callbacks. */
#include <psz_stage_v4.h>

void MagEffectHost_BindCallbacks(MagEffectCallbackHostV4 *host, u32 val_a, u32 val_b, u32 val_c, u32 val_d)
{
    host->param_a = val_a;
    host->param_b = val_b;
    host->param_c = val_c;
    host->param_d = val_d;
    host->target_payload = 0;
    STAGE_V4_ASSIGN_CB(host->on_hit_cb, g_MagEffectOnHitCbThumbV4);
    host->on_hit_arg = host;
    STAGE_V4_ASSIGN_CB(host->on_end_cb, g_MagEffectOnEndCbThumbV4);
    host->on_end_arg = host;
}
