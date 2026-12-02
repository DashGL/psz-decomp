// FUN_020c14e0 - readable. matched: src/arm9/FUN_020c14e0.c
/* Initialize a 3-word SoundHandle to invalid ID and zero flags/parameter. */
#include <psz_engine.h>

SoundHandle *SoundHandle_Init(SoundHandle *handle)
{
    handle->id = AUDIO_HANDLE_INVALID;
    handle->flags = 0;
    handle->aux_val = 0;
    return handle;
}
