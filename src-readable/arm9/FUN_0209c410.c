// FUN_0209c410 - readable. matched: src/arm9/FUN_0209c410.c
/* Read the active global area override stage and sub-index bytes into outputs if the override flag is set. */
#include <psz_net_ext.h>

extern u8 g_AreaOverrideActive[];
extern u8 g_AreaOverrideSub[];
extern u8 g_AreaOverrideStage[];

s32 AreaOverride_Read(s32 *out_stage, s32 *out_sub)
{
    if (g_AreaOverrideActive[0]) {
        *out_stage = g_AreaOverrideStage[0];
        *out_sub = g_AreaOverrideSub[0];
        return 1;
    }
    return 0;
}
