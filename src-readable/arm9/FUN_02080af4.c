// FUN_02080af4 - readable. matched: src/arm9/FUN_02080af4.c
/* Optionally stop an ActorFx slot's sound through the sound manager and clear its active flag. */
#include <psz_gameplay_v3.h>

void ActorFxSlot_ClearSound(ActorFxSlot *slot, s32 stop_sound)
{
    if (stop_sound)
        Gp3_SoundStopById(Gp3_SoundMgrGetInstance(), slot->sound_id);
    slot->active_flag = 0;
}
