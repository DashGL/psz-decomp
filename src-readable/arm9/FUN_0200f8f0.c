// FUN_0200f8f0 - readable. matched: src/arm9/FUN_0200f8f0.c
/* Load a sequence archive file from the current sound archive into heap if not already cached. */
#include <psz_sdk_arm_v3.h>

void *NNS_SndArcLoadSeqArc(u32 file_id, void *heap, u32 set_addr)
{
    void *addr = NNS_SndArcGetFileAddress(file_id);
    void *arc_ctx;

    if (!addr) {
        arc_ctx = set_addr ? NNS_SndArcGetCurrent() : 0;
        addr = NNSi_SndArcLoadFile(file_id, NNSi_SndArcDisposeSeq, arc_ctx, file_id, heap);
        if (set_addr && addr)
            NNS_SndArcSetFileAddress(file_id, addr);
    }
    return addr;
}
