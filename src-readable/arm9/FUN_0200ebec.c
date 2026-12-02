// FUN_0200ebec - readable. matched: src/arm9/FUN_0200ebec.c
/* Look up a sequence archive info record by index in the active sound archive INFO block. */
#include <psz_sdk_arm.h>

NnsSndArcSeqArcInfo *NNS_SndArcGetSeqArcInfo(s32 seq_arc_no)
{
    NnsSndArc *arc = g_NnsSndArcCurrent;
    NnsSndArcInfoHeader *info_hdr = arc->info;
    u32 tbl_off = info_hdr->seq_arc_info_off;
    NnsSndArcOffsetTable *tbl = SDK_ARM_ARC_OFFSET_TABLE(info_hdr, tbl_off);
    u32 entry_off;
    NnsSndArcInfoHeader *info_base;

    if (!tbl)
        return 0;
    if (seq_arc_no < 0)
        return 0;
    if (SDK_ARM_U32(seq_arc_no) >= tbl->count)
        return 0;
    entry_off = tbl->offsets[seq_arc_no];
    info_base = arc->info;
    return SDK_ARM_REL_PTR(info_base, entry_off);
}
