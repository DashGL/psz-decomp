// FUN_020c1624 - readable. matched: src/arm9/FUN_020c1624.c
/* Allocate and construct a 272-byte SoundManager instance. */
#include <psz_engine_v3.h>

SoundManager *SoundMgr_Create(u32 arg)
{
    SoundManager *created = psz_new(SOUND_MGR_ALLOC_SIZE);
    if (created)
        created = SoundMgr_Ctor(created, arg);
    return created;
}
