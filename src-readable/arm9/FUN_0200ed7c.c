// FUN_0200ed7c - readable. matched: src/arm9/FUN_0200ed7c.c
/* Look up a sequence player info record by index in the active sound archive INFO block. */
#include <psz_sdk_arm.h>

void *NNS_SndArcGetPlayerInfo(s32 player_no)
{
    NnsSndArc *arc = g_NnsSndArcCurrent;
    NnsSndArcInfoHeader *info_hdr = arc->info;
    u32 tbl_off = info_hdr->player_info_off;
    NnsSndArcOffsetTable *tbl = SDK_ARM_ARC_OFFSET_TABLE(info_hdr, tbl_off);
    u32 entry_off;
    NnsSndArcInfoHeader *info_base;

    if (!tbl)
        return 0;
    if (player_no < 0)
        return 0;
    if (SDK_ARM_U32(player_no) >= tbl->count)
        return 0;
    entry_off = tbl->offsets[player_no];
    info_base = arc->info;
    return SDK_ARM_REL_PTR(info_base, entry_off);
}
