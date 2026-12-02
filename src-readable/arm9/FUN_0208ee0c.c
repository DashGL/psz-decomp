// FUN_0208ee0c - readable. matched: src/arm9/FUN_0208ee0c.c
/* Look up the room tag registered for a stage switch kind in [0..1], or -1 when invalid. */
#include <psz_net.h>

extern s32 g_StageSwitchTagTable[];

s32 StageSwitch_GetMappedTag(s32 kind_idx)
{
    if (kind_idx >= 0 && kind_idx < NET_SWITCH_TAG_COUNT)
        return g_StageSwitchTagTable[kind_idx];
    return NET_SENTINEL_NONE;
}
