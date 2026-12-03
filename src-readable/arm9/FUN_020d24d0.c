// FUN_020d24d0 - readable. matched: src/arm9/FUN_020d24d0.c
/* Decode and process all complete "\final\"-terminated frames in the incoming GStats buffer. */
#include "psz_upper_v8.h"

s32 Gstats_ProcessIncomingBuffer(s8 *buf, s32 remaining)
{
    s32 initial_len = remaining;
    const s8 *tag_pos;
    s32 frame_len;
    tag_pos = Gstats_FindFinalTag(buf, remaining);
    while (remaining > 0 && tag_pos) {
        g_GstatsXorKeyPtrSym = g_GstatsGameSpy3DKey;
        frame_len = tag_pos - buf;
        Gstats_XorBuffer(buf, frame_len);
        Gstats_ProcessResponse(UPPER8_AS_CHAR_PTR(buf), frame_len);
        remaining -= frame_len + GSTATS_FINAL_TAG_LEN;
        buf = UPPER8_AS_S8_PTR(tag_pos) + GSTATS_FINAL_TAG_LEN;
        if (remaining > 0)
            tag_pos = Gstats_FindFinalTag(buf, remaining);
    }
    return initial_len - remaining;
}
