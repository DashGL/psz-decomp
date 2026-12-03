// FUN_0200fd4c - readable. matched: src/arm9/FUN_0200fd4c.c
/* Iterate a sound archive group iterator and load every sequence entry matching group_tag. */
#include <psz_sdk_arm_v3.h>

s32 NNS_SndArcLoadGroup(void *heap, void *iter, s32 group_tag, void *arc_ctx, void *arg)
{
    NnsV3FsFileId cursor = NNSi_SndArcGroupIterInit();
    NnsV3SndArcGroupItem item;
    s32 has_next;

    if (!iter)
        return 0;
    has_next = NNSi_SndArcGroupIterNext(iter, &item, &cursor);
    while (has_next) {
        if (item.type == NNS_V3_SND_ARC_GROUP_TYPE_SEQ && group_tag == item.group_tag) {
            if (!NNSi_SndArcLoadGroupEntry(heap, item.index, arc_ctx, arg))
                return 0;
        }
        has_next = NNSi_SndArcGroupIterNext(iter, &item, &cursor);
    }
    return 1;
}
