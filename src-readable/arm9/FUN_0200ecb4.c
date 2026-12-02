// FUN_0200ecb4 - readable. matched: src/arm9/FUN_0200ecb4.c
/* Look up a wave archive info record by index in the active sound archive INFO block. */
#include <psz_sdk_arm.h>

void *NNS_SndArcGetWaveArcInfo(s32 wave_arc_no)
{
    NnsSndArc *arc = g_NnsSndArcCurrent;
    NnsSndArcInfoHeader *info_hdr = arc->info;
    u32 tbl_off = info_hdr->wave_arc_info_off;
    NnsSndArcOffsetTable *tbl = SDK_ARM_ARC_OFFSET_TABLE(info_hdr, tbl_off);
    u32 entry_off;
    NnsSndArcInfoHeader *info_base;

    if (!tbl)
        return 0;
    if (wave_arc_no < 0)
        return 0;
    if (SDK_ARM_U32(wave_arc_no) >= tbl->count)
        return 0;
    entry_off = tbl->offsets[wave_arc_no];
    info_base = arc->info;
    return SDK_ARM_REL_PTR(info_base, entry_off);
}
