// FUN_020b99fc - readable. matched: src/arm9/FUN_020b99fc.c
/* Cache the initial tag value from src_tag when the tracker holds -1, mirroring it to out_tag. */
#include <psz_engine_v2.h>

void CombatTrack_CacheInitialTag(CombatTrackCtx *track, CombatTagSource *src_tag, CombatTagOut *out_tag)
{
    if (track->cached_tag == PARTY_MEMBER_EMPTY) {
        s8 *tag_buf = src_tag->tag_ptr;
        s32 initial_tag = tag_buf[0];
        out_tag->tag_value = initial_tag;
        track->cached_tag = initial_tag;
    }
}
