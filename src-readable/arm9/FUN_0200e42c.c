// FUN_0200e42c - readable. matched: src/arm9/FUN_0200e42c.c
/* Release a sound stream's hardware alarm, unlink it from the active list, and clear its active bit. */
#include <psz_sdk_arm_v2.h>

u32 NNSi_SndStrmFreeResources(NnsV2SndStrmRaw *strm)
{
    u32 updated_flags;

    NNS_SndFreeAlarm(strm->alarm_no);
    NNS_FndRemoveListObject(&g_NnsSndStrmList, strm);
    updated_flags = strm->flags & ~NNS_SND_STRM_FLAG_ACTIVE;
    strm->flags = updated_flags;
    return updated_flags;
}
